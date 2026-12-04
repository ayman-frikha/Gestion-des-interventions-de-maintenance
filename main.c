#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "types.h"
#include "equipment/equipements.h"
#include "demande/demande.h"
#include "file des intervention/intervention.h"
#include "techniciens/techniciens.h"
#include "escalade/escalade.h"
#include "maintenance/maintenance.h"
#include "historique-stat/historique-stat.h"

/* ================== Donnees du programme ================== */
static noeudeq       *parc     = NULL;
static noeudtech     *techs    = NULL;
static noeuddemande  *demandes = NULL;
static FilePriorite   fp;
static Pile          *pileOp   = NULL;
static PlanPreventif *plans    = NULL;
static Date           aujourdhui;
static int            finEntree = 0;   /* 1 si l'entree standard est fermee */

/* ================== Saisies ================== */
static void viderLigne(void) {
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
    if (c == EOF) {
        finEntree = 1;
    }
}

static int lireEntier(const char *message) {
    int x;
    int r;
    while (1) {
        printf("%s", message);
        r = scanf("%d", &x);
        if (r == EOF) {
            finEntree = 1;
            return 0;
        }
        viderLigne();
        if (r == 1) {
            return x;
        }
        printf("Saisie invalide, entrez un nombre.\n");
    }
}

static int lireEntierEntre(const char *message, int min, int max) {
    int x = lireEntier(message);
    while (!finEntree && (x < min || x > max)) {
        printf("Valeur attendue entre %d et %d.\n", min, max);
        x = lireEntier(message);
    }
    if (finEntree) {
        return min;
    }
    return x;
}

static float lireReelPositif(const char *message) {
    float x;
    int r;
    while (1) {
        printf("%s", message);
        r = scanf("%f", &x);
        if (r == EOF) {
            finEntree = 1;
            return 0.0f;
        }
        viderLigne();
        if (r == 1 && x >= 0) {
            return x;
        }
        printf("Saisie invalide, entrez un nombre positif.\n");
    }
}

static void lireTexte(const char *message, char *dest, int taille) {
    int i;
    dest[0] = '\0';
    while (!finEntree && dest[0] == '\0') {
        printf("%s", message);
        if (fgets(dest, taille, stdin) == NULL) {
            finEntree = 1;
            dest[0] = '\0';
            return;
        }
        i = 0;
        while (dest[i] != '\0' && dest[i] != '\n') {
            i++;
        }
        if (dest[i] == '\n') {
            dest[i] = '\0';
        } else {
            viderLigne();          /* texte trop long : on ignore la fin de la ligne */
        }
    }
}

static Date lireDate(const char *message) {
    Date d;
    int r;
    while (1) {
        printf("%s", message);
        r = scanf("%d %d %d", &d.jour, &d.mois, &d.annee);
        if (r == EOF) {
            finEntree = 1;
            return aujourdhui;
        }
        viderLigne();
        if (r == 3 && d.annee >= 1900 && d.annee <= 2100 && d.mois >= 1 && d.mois <= 12
            && d.jour >= 1 && d.jour <= joursdansmois(d.mois, d.annee)) {
            return d;
        }
        printf("Date invalide (format : jj mm aaaa).\n");
    }
}

static CodePanne lireCodePanne(void) {
    printf("Codes : 0 Electrique | 1 Mecanique | 2 Hydraulique | 3 Logiciel | 4 Autre\n");
    return (CodePanne)lireEntierEntre("Code de panne : ", 0, 4);
}

/* ================== Sauvegarde / liberation ================== */
static void sauvegarderTout(void) {
    sauvegarderEquipements(parc);
    sauvegarderTechniciens(techs);
    sauvegarderDemandes(demandes);
    sauvegarderOperations(pileOp);
    sauvegarderPlans(plans);
}

static void libererTout(void) {
    libererFilePriorite(&fp);
    libererpile(pileOp);
    libererPlans(plans);

    while (parc != NULL) {
        noeudeq *s = parc->suivant;
        free(parc);
        parc = s;
    }
    while (techs != NULL) {
        noeudtech *s = techs->suivant;
        free(techs);
        techs = s;
    }
    while (demandes != NULL) {
        noeuddemande *s = demandes->suivant;
        free(demandes->demande);
        free(demandes);
        demandes = s;
    }
}

/* ================== 1. Equipements ================== */
static void menuEquipements(void) {
    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n--- EQUIPEMENTS ---\n");
        printf("1. Ajouter\n2. Supprimer\n3. Afficher le parc\n4. Fiche d'un equipement\n5. Changer l'etat\n0. Retour\n");
        choix = lireEntierEntre("Choix : ", 0, 5);
        if (choix == 1) {
            int id = lireEntier("ID : ");
            if (rechercherEquipement(parc, id) != NULL) {
                printf("Un equipement #%d existe deja.\n", id);
            } else {
                char nom[50], type[30], loc[50];
                lireTexte("Nom : ", nom, 50);
                lireTexte("Type : ", type, 30);
                lireTexte("Localisation : ", loc, 50);
                int crit = lireEntierEntre("Criticite (1-5) : ", 1, 5);
                Date mes = lireDate("Date de mise en service (jj mm aaaa) : ");
                Date aucune = {0, 0, 0};
                if (finEntree) {
                    return;
                }
                parc = ajouterEquipement(parc, creerEquipement(id, nom, type, loc, crit, EN_SERVICE, mes, aucune, 0));
                printf("Equipement #%d ajoute.\n", id);
                sauvegarderTout();
            }
        } else if (choix == 2) {
            int id = lireEntier("ID a supprimer : ");
            if (rechercherEquipement(parc, id) == NULL) {
                printf("Equipement #%d introuvable.\n", id);
            } else if (autreDemandeOuverte(demandes, id, -1)) {
                printf("Impossible : une demande est encore ouverte sur l'equipement #%d.\n", id);
            } else {
                parc = supprimerEquipement(parc, id);
                printf("Equipement #%d supprime.\n", id);
                sauvegarderTout();
            }
        } else if (choix == 3) {
            afficherParc(parc);
        } else if (choix == 4) {
            int id = lireEntier("ID : ");
            afficherDetailEquipement(rechercherEquipement(parc, id));
        } else if (choix == 5) {
            int id = lireEntier("ID : ");
            printf("Etats : 0 En service | 1 En panne | 2 En maintenance | 3 Hors service\n");
            int etat = lireEntierEntre("Nouvel etat : ", 0, 3);
            if (changeretat(parc, id, (EtatEquipement)etat)) {
                printf("Etat mis a jour.\n");
                sauvegarderTout();
            }
        }
    }
}

/* ================== 2. Techniciens ================== */
static void menuTechniciens(void) {
    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n--- TECHNICIENS ---\n");
        printf("1. Ajouter\n2. Supprimer\n3. Afficher tous\n4. Changer la disponibilite\n0. Retour\n");
        choix = lireEntierEntre("Choix : ", 0, 4);
        if (choix == 1) {
            int id = lireEntier("ID : ");
            if (rechercherTechnicien(techs, id) != NULL) {
                printf("Un technicien #%d existe deja.\n", id);
            } else {
                Technicien t;
                t.id = id;
                lireTexte("Nom : ", t.nom, 50);
                t.specialite = lireCodePanne();
                t.chargeMax = lireEntierEntre("Charge maximale (1-10) : ", 1, 10);
                t.charge = 0;
                t.disponible = 1;
                if (finEntree) {
                    return;
                }
                techs = ajouterTechnicien(techs, t);
                printf("Technicien #%d ajoute.\n", id);
                sauvegarderTout();
            }
        } else if (choix == 2) {
            int id = lireEntier("ID a supprimer : ");
            noeudtech *t = rechercherTechnicien(techs, id);
            if (t == NULL) {
                printf("Technicien #%d introuvable.\n", id);
            } else if (t->info.charge > 0) {
                printf("Impossible : le technicien #%d a des interventions en cours.\n", id);
            } else {
                techs = supprimerTechnicien(techs, id);
                printf("Technicien #%d supprime.\n", id);
                sauvegarderTout();
            }
        } else if (choix == 3) {
            affichertoutTechnicien(techs);
        } else if (choix == 4) {
            int id = lireEntier("ID : ");
            int dispo = lireEntierEntre("0 = absent, 1 = present : ", 0, 1);
            if (changerDisponibilite(techs, id, dispo)) {
                printf("Disponibilite mise a jour.\n");
                sauvegarderTout();
            }
        }
    }
}

/* ================== 3. Demandes ================== */
static void menuDemandes(void) {
    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n--- DEMANDES ---\n");
        printf("1. Creer une demande\n2. Annuler une demande\n3. Afficher la file de priorite\n4. Afficher toutes les demandes\n5. Detail d'une demande\n0. Retour\n");
        choix = lireEntierEntre("Choix : ", 0, 5);
        if (choix == 1) {
            int idEq = lireEntier("ID de l'equipement : ");
            CodePanne code = lireCodePanne();
            int grav = lireEntierEntre("Gravite (1-5) : ", 1, 5);
            char desc[200];
            lireTexte("Description : ", desc, 200);
            if (finEntree) {
                return;
            }
            Demande *d = creerDemande(parc, &demandes, &fp, idEq, code, grav, desc, aujourdhui);
            if (d != NULL) {
                afficherdemande(d);
                sauvegarderTout();
            }
        } else if (choix == 2) {
            int id = lireEntier("ID de la demande : ");
            if (annulerDemande(demandes, &fp, parc, id)) {
                printf("Demande #%d annulee.\n", id);
                sauvegarderTout();
            }
        } else if (choix == 3) {
            if (consulterProchaine(&fp) == NULL) {
                printf("La file de priorite est vide.\n");
            } else {
                afficherFilePriorite(&fp);
            }
        } else if (choix == 4) {
            afficherToutesDemandes(demandes);
        } else if (choix == 5) {
            int id = lireEntier("ID de la demande : ");
            noeuddemande *nd = rechercherDemande(demandes, id);
            if (nd == NULL) {
                printf("Demande #%d introuvable.\n", id);
            } else {
                afficherdemande(nd->demande);
            }
        }
    }
}

/* ================== 4. Interventions ================== */
static void menuInterventions(void) {
    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n--- INTERVENTIONS ---\n");
        printf("1. Demarrer la prochaine intervention\n2. Cloturer une intervention\n3. Interventions en cours\n4. Toutes les interventions\n0. Retour\n");
        choix = lireEntierEntre("Choix : ", 0, 4);
        if (choix == 1) {
            if (demarrerIntervention(&fp, techs, parc, pileOp, genererIdOperation(pileOp), aujourdhui) != NULL) {
                sauvegarderTout();
            }
        } else if (choix == 2) {
            AfficherOperationsEnCours(pileOp);
            int id = lireEntier("ID de l'operation a cloturer : ");
            float duree = lireReelPositif("Duree (heures) : ");
            float cout = lireReelPositif("Cout (DT) : ");
            char rapport[200];
            lireTexte("Rapport : ", rapport, 200);
            if (finEntree) {
                return;
            }
            if (cloturerIntervention(pileOp, demandes, techs, parc, id, aujourdhui, duree, cout, rapport)) {
                sauvegarderTout();
            }
        } else if (choix == 3) {
            AfficherOperationsEnCours(pileOp);
        } else if (choix == 4) {
            AfficherToutOperation(pileOp);
        }
    }
}

/* ================== 5. Retards (A+) ================== */
static void menuRetards(void) {
    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n--- RETARDS ET ESCALADE (A+) ---\n");
        printf("1. Escalader les demandes en retard\n2. Lister les demandes en retard\n0. Retour\n");
        choix = lireEntierEntre("Choix : ", 0, 2);
        if (choix == 1) {
            int n = escaladerDemandes(&fp, demandes, aujourdhui);
            printf("%d demande(s) escaladee(s).\n", n);
            if (n > 0) {
                sauvegarderTout();
            }
        } else if (choix == 2) {
            listerEnRetard(demandes, aujourdhui);
        }
    }
}

/* ================== 6. Preventif (C+) ================== */
static void menuPreventif(void) {
    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n--- MAINTENANCE PREVENTIVE (C+) ---\n");
        printf("1. Ajouter un plan\n2. Afficher les plans\n3. Nombre de plans echus\n4. Generer les demandes preventives\n");
        printf("5. MTBF d'un equipement\n6. Pannes recurrentes d'un equipement\n7. Trier le parc par MTBF\n0. Retour\n");
        choix = lireEntierEntre("Choix : ", 0, 7);
        if (choix == 1) {
            int idEq = lireEntier("ID de l'equipement : ");
            if (rechercherEquipement(parc, idEq) == NULL) {
                printf("Equipement #%d introuvable.\n", idEq);
            } else {
                int freq = lireEntierEntre("Frequence (jours, 1-365) : ", 1, 365);
                Date debut = lireDate("Date de depart (jj mm aaaa) : ");
                if (finEntree) {
                    return;
                }
                plans = ajouterPlan(plans, idEq, freq, debut);
                printf("Plan ajoute.\n");
                sauvegarderTout();
            }
        } else if (choix == 2) {
            afficherPlans(plans, aujourdhui);
        } else if (choix == 3) {
            printf("%d plan(s) echu(s).\n", verifierPlans(plans, aujourdhui));
        } else if (choix == 4) {
            int n = genererPreventives(plans, parc, &demandes, &fp, aujourdhui);
            printf("%d demande(s) preventive(s) generee(s).\n", n);
            sauvegarderTout();
        } else if (choix == 5) {
            int idEq = lireEntier("ID de l'equipement : ");
            float mtbf = calculerMTBF(pileOp, idEq);
            if (mtbf < 0) {
                printf("Pas assez d'interventions pour calculer le MTBF (au moins 2).\n");
            } else if (mtbf == 0.0f) {
                printf("MTBF de l'equipement #%d : 0 jour (pannes le meme jour)\n", idEq);
            } else {
                printf("MTBF de l'equipement #%d : %.1f jours\n", idEq, mtbf);
            }
        } else if (choix == 6) {
            int idEq = lireEntier("ID de l'equipement : ");
            CodePanne code = lireCodePanne();
            int n = compterPannes(pileOp, idEq, code);
            printf("%d intervention(s) %s sur l'equipement #%d", n, CodePannetotext(code), idEq);
            if (detecterRecurrences(pileOp, idEq, code)) {
                printf("  -> PANNE RECURRENTE");
            }
            printf("\n");
        } else if (choix == 7) {
            parc = trierParMTBF(parc, pileOp);
            noeudeq *aux = parc;
            printf("Parc trie par MTBF croissant (les moins fiables d'abord) :\n");
            while (aux != NULL) {
                float m = calculerMTBF(pileOp, aux->data.id);
                if (m < 0) {
                    printf("  #%d %-20s MTBF = pas assez de donnees\n", aux->data.id, aux->data.nom);
                } else {
                    printf("  #%d %-20s MTBF = %.1f j\n", aux->data.id, aux->data.nom, m);
                }
                aux = aux->suivant;
            }
            sauvegarderTout();
        }
    }
}

/* ================== 7. Statistiques ================== */
static void menuStatistiques(void) {
    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n--- STATISTIQUES ---\n");
        printf("1. Tableau de bord\n2. Historique d'un equipement\n3. Historique des interventions\n4. Classement des equipements par cout\n5. Interventions par priorite\n0. Retour\n");
        choix = lireEntierEntre("Choix : ", 0, 5);
        if (choix == 1) {
            afficherTableauDeBord(pileOp, parc, demandes);
        } else if (choix == 2) {
            int idEq = lireEntier("ID de l'equipement : ");
            historiqueEquipement(pileOp, parc, idEq);
        } else if (choix == 3) {
            afficherHistoriqueOperation(pileOp);
        } else if (choix == 4) {
            classementEquipementsParCout(parc, pileOp);
        } else if (choix == 5) {
            interventionsParPriorite(pileOp, demandes);
        }
    }
}

/* ================== Programme principal ================== */
int main(void) {
    printf("=== GESTION DES INTERVENTIONS DE MAINTENANCE ===\n");
    aujourdhui = lireDate("Date du jour (jj mm aaaa) : ");

    parc     = chargerEquipements();
    techs    = chargerTechniciens();
    demandes = chargerDemandes();
    initialiserFilePriorite(&fp);
    reconstruireFile(&fp, demandes);
    pileOp   = chargerOperations();
    plans    = chargerPlans();

    /* Actions automatiques au demarrage (A+ et C+) */
    int nbEscalades   = escaladerDemandes(&fp, demandes, aujourdhui);
    int nbPreventives = genererPreventives(plans, parc, &demandes, &fp, aujourdhui);
    printf("Au demarrage : %d demande(s) escaladee(s), %d demande(s) preventive(s) generee(s).\n",
           nbEscalades, nbPreventives);
    sauvegarderTout();

    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n=== MENU PRINCIPAL ===   (date : %02d/%02d/%04d)\n",
               aujourdhui.jour, aujourdhui.mois, aujourdhui.annee);
        printf("1. Equipements\n2. Techniciens\n3. Demandes\n4. Interventions\n");
        printf("5. Retards et escalade (A+)\n6. Maintenance preventive (C+)\n7. Statistiques\n0. Quitter\n");
        choix = lireEntierEntre("Choix : ", 0, 7);
        if (choix == 1) {
            menuEquipements();
        } else if (choix == 2) {
            menuTechniciens();
        } else if (choix == 3) {
            menuDemandes();
        } else if (choix == 4) {
            menuInterventions();
        } else if (choix == 5) {
            menuRetards();
        } else if (choix == 6) {
            menuPreventif();
        } else if (choix == 7) {
            menuStatistiques();
        }
    }

    sauvegarderTout();
    libererTout();
    printf("Donnees sauvegardees. Au revoir.\n");
    return 0;
}
