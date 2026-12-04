# Gestion des interventions de maintenance

Application console en C qui suit chaque équipement d'un parc industriel tout au long du cycle de maintenance :

**demande → file de priorité → intervention (technicien) → clôture → historique et statistiques**

Projet de Programmation C — ENSI, II1, A.U. 2026-2027.

---

## 1. Compilation et exécution

Compilateur : `gcc` (testé sous Windows avec MinGW).

```bash
gcc -o maintenance main.c demande/demande.c equipment/equipment.c escalade/escalade.c "file des intervention/intervention.c" historique-stat/historique-stat.c maintenance/maintenance.c techniciens/techniciens.c
```

Puis :

```bash
./maintenance
```

Les guillemets autour de `"file des intervention/intervention.c"` sont obligatoires (le nom du dossier contient des espaces).

---

## 2. Utilisation

### Au démarrage
1. Le programme demande **la date du jour** (`jj mm aaaa`). Elle est utilisée pour toutes les actions de la session.
2. Il **charge les données** des fichiers (s'ils existent).
3. Il lance **automatiquement** :
   - l'**escalade** des demandes en retard (module A+) ;
   - la **génération des demandes préventives** dont le plan est arrivé à échéance (module C+).

### Menu principal
```
1. Equipements                 ajouter · supprimer · afficher le parc · fiche · changer l'etat
2. Techniciens                 ajouter · supprimer · afficher tous · changer la disponibilite
3. Demandes                    creer · annuler · file de priorite · toutes les demandes · detail
4. Interventions               demarrer · cloturer · en cours · toutes
5. Retards et escalade (A+)    escalader · lister les demandes en retard
6. Maintenance preventive (C+) ajouter un plan · afficher les plans · plans echus · generer
                               · MTBF · pannes recurrentes · trier le parc par MTBF
7. Statistiques                tableau de bord · historique d'un equipement · historique des
                               interventions · classement par cout · interventions par priorite
0. Quitter
```

### Sauvegarde
Les données sont **sauvegardées automatiquement après chaque action** qui les modifie, et à la sortie du programme.

| Fichier | Contenu | Format d'une ligne |
|---|---|---|
| `equipements.dat` | parc | `id\|nom\|type\|localisation\|criticite\|etat\|mise en service\|derniere intervention\|nbPannes` |
| `techniciens.txt` | techniciens | `id\|nom\|specialite\|charge\|chargeMax\|disponible` |
| `demandes.txt` | demandes | `id\|idEquip\|gravite\|priorite\|code\|nbSignalements\|statut\|date\|echeance\|description` |
| `operations.txt` | interventions | `id\|idDemande\|idEquip\|idTech\|code\|debut\|fin\|duree\|cout\|rapport` |
| `plans.txt` | plans préventifs | `idEquip\|frequence\|derniere\|prochaine` |

La file de priorité n'est pas sauvegardée : elle est **reconstruite** au démarrage à partir des demandes `EN_ATTENTE`.

---

## 3. Modules

### Modules obligatoires

| Module | Dossier | Rôle |
|---|---|---|
| Équipements | `equipment/` | Parc en liste chaînée : ajout, suppression, recherche, fiche, changement d'état, criticité (1 à 5). |
| Demandes | `demande/` | Création avec **détection des doublons** et **priorité calculée**, annulation, affichage. |
| File des interventions | `file des intervention/` | File de priorité = **tableau de 4 files FIFO** (une par niveau). |
| Techniciens et interventions | `techniciens/` | Techniciens (spécialité, charge, disponibilité) ; démarrage et clôture des interventions ; historique en **pile**. |
| Historique et statistiques | `historique-stat/` | Historique par équipement, durée moyenne, coût total, taux de disponibilité, équipement le plus en panne, classement par coût (arbre binaire de recherche). |

### Module complémentaire A+ — Délais cibles et escalade (`escalade/`)
- **Besoin :** une demande de priorité basse peut attendre indéfiniment (famine), et le responsable ne voit pas les demandes en retard.
- **Fonctionnement :** à sa création, chaque demande reçoit une **échéance** selon sa priorité. Une demande en attente qui dépasse son échéance est retirée de sa file, **monte d'un niveau** et reçoit une nouvelle échéance. Les demandes en retard sont consultables.
- **Sous-programmes :** `calculerEcheance`, `joursentre`, `lendemain`, `escaladerDemandes`, `listerEnRetard` (et `retirerDemandeDeLaFile` du module file).

### Module complémentaire C+ — Fiabilité et maintenance préventive (`maintenance/`)
- **Besoin :** le système est purement réactif, et les pannes qui reviennent ne sont pas repérées.
- **Fonctionnement :**
  1. **Pannes récurrentes** : comptage des interventions par équipement et par code de panne.
  2. **MTBF** (temps moyen entre deux pannes) par équipement, et tri du parc du moins fiable au plus fiable.
  3. **Plans préventifs** (tous les N jours) : les plans arrivés à échéance génèrent une demande préventive, sauf si une demande équivalente est déjà ouverte.
- **Sous-programmes :** `compterPannes`, `detecterRecurrences`, `calculerMTBF`, `trierParMTBF`, `ajouterPlan`, `verifierPlans`, `genererPreventives`.

---

## 4. Règles de gestion

**Priorité calculée** : score = criticité de l'équipement (1-5) × gravité de la panne (1-5).

| Score | Priorité | Délai cible |
|---|---|---|
| ≥ 15 | CRITIQUE | 1 jour |
| 8 à 14 | HAUTE | 3 jours |
| 4 à 7 | MOYENNE | 7 jours |
| < 4 | BASSE | 14 jours |

**Doublons** : une nouvelle demande sur le même équipement, avec le même code de panne, alors qu'une demande est déjà ouverte, n'est pas créée : la demande existante voit son nombre de signalements augmenter.

**Choix de l'intervention** : on parcourt la file de la priorité la plus haute à la plus basse, dans l'ordre d'arrivée, et on démarre la **première demande pour laquelle un technicien de la bonne spécialité est disponible**. Les demandes sans technicien restent en attente (message affiché), sans bloquer les autres.

**État d'un équipement**
- nouvelle panne → `EN_PANNE` (et `nbPannes` augmente) ;
- intervention démarrée → `EN_MAINTENANCE` ;
- intervention clôturée → `EN_MAINTENANCE` si une autre intervention est en cours dessus, `EN_PANNE` si une autre demande attend, sinon `EN_SERVICE` ;
- demande annulée → `EN_SERVICE` s'il n'y a plus aucune demande ouverte ;
- un équipement `HORS_SERVICE` ne reçoit plus de demandes (ni préventives).

**Contrôles de saisie** : nombres et dates vérifiés (y compris les années bissextiles), identifiants uniques, impossible de supprimer un équipement qui a une demande ouverte ou un technicien qui a une intervention en cours.

---

## 5. Notions du cours utilisées

| Notion | Utilisation |
|---|---|
| Structures, `enum`, `typedef` | `Equipement`, `Demande`, `Technicien`, `Operation`, `Date`, `PlanPreventif` (`types.h`) |
| Pointeurs, allocation dynamique | toutes les listes, files et piles (`malloc` / `free`) |
| Listes chaînées | parc, demandes, techniciens, plans préventifs |
| Files (FIFO) | file de priorité : 4 files, une par niveau |
| Piles (LIFO) | historique des interventions |
| Arbre binaire de recherche | classement des équipements par coût de maintenance |
| Récursivité | insertion, parcours et libération de l'arbre |
| Fichiers | sauvegarde et chargement des données |
| Modularité | un dossier par module, avec son `.h` et son `.c` |

---

## 6. Structure du dépôt

```
.
├── main.c                      menu principal, saisies, sauvegarde automatique
├── types.h                     toutes les structures et énumérations
├── equipment/                  equipements.h, equipment.c
├── demande/                    demande.h, demande.c
├── file des intervention/      intervention.h, intervention.c
├── techniciens/                techniciens.h, techniciens.c
├── escalade/                   escalade.h, escalade.c          (module A+)
├── maintenance/                maintenance.h, maintenance.c    (module C+)
└── historique-stat/            historique-stat.h, historique-stat.c
```

---

## 7. Limites connues
- Les années bissextiles sont simplifiées : toute année divisible par 4 est bissextile (exact de 1901 à 2099).
- Une demande préventive en attente compte comme une demande ouverte : si une réparation est clôturée alors qu'une préventive attend sur la même machine, la machine reste affichée `EN_PANNE`.
- Les champs texte ne doivent pas contenir le caractère `|` (séparateur des fichiers).

---

## 8. Équipe

- Ayman Frikha
- Ahmed Seddik
- Mohamed Dhia Akremi
