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

//global data needed 
noeudeq       *parc      = NULL;
noeudtech     *techs     = NULL;
noeuddemande  *demandes  = NULL;
FilePriorite   fp;
Pile          *pileOp    = NULL;
PlanPreventif *plans     = NULL;
Date           aujourdhui;
int            finEntree = 0;  
//this is made for clearing the input buffer and clearing the terminal screen after each operation (diffrent os support)
void effacerEcran(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void viderLigne(void) {
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
    if (c == EOF) {
        finEntree = 1;
    }
}

void attendreRetour(void) {
    if (finEntree) {
        return;
    }
    printf("\n  +--------------------------------------------------------+\n");
    printf("  |  Appuyez sur Entree pour continuer...                  |\n");
    printf("  +--------------------------------------------------------+\n");
    viderLigne();
    effacerEcran();
}

//input data with clean check for end of file to avoid infinite loops
int lireEntier(const char *message) {
    int x;
    int r;
    while (1) {
        printf("  > %s", message);
        r = scanf("%d", &x);
        if (r == EOF) {
            finEntree = 1;
            return 0;
        }
        viderLigne();
        if (r == 1) {
            return x;
        }
        printf("  [!] Saisie invalide, entrez un nombre.\n");
    }
}

int lireEntierEntre(const char *message, int min, int max) {
    int x = lireEntier(message);
    while (!finEntree && (x < min || x > max)) {
        printf("  [!] Valeur attendue entre %d et %d.\n", min, max);
        x = lireEntier(message);
    }
    if (finEntree) {
        return min;
    }
    return x;
}

float lireReelPositif(const char *message) {
    float x;
    int r;
    while (1) {
        printf("  > %s", message);
        r = scanf("%f", &x);
        if (r == EOF) {
            finEntree = 1;
            return 0.0f;
        }
        viderLigne();
        if (r == 1 && x >= 0) {
            return x;
        }
        printf("  [!] Saisie invalide, entrez un nombre positif.\n");
    }
}

void lireTexte(const char *message, char *dest, int taille) { // thid fonction reads use inputs clean with no \n 
    int i;
    dest[0] = '\0';
    while (!finEntree && dest[0] == '\0') {
        printf("  > %s", message);
        if (fgets(dest, taille, stdin) == NULL) { //fgets allow to read the spaces
            finEntree = 1;
            dest[0] = '\0';
            return;
        }
        i = 0;
        while (dest[i] != '\0' && dest[i] != '\n') {
            i++;
        }
        if (dest[i] == '\n') {  //cleaning the text from \n 
            dest[i] = '\0'; 
        } else {
            viderLigne();          
        }
    }
}

Date lireDate(const char *message) {
    Date d;
    int r;
    while (1) {
        printf("  > %s", message);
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
        printf("  [!] Date invalide (format : jj mm aaaa).\n");
    }
}

CodePanne lireCodePanne(void) {
    printf("  Codes : 0 Electrique | 1 Mecanique | 2 Hydraulique | 3 Logiciel | 4 Autre\n");
    return (CodePanne)lireEntierEntre("Code de panne : ", 0, 4);
}

//save fonctions
void sauvegarderTout(void) {
    sauvegarderEquipements(parc);
    sauvegarderTechniciens(techs);
    sauvegarderDemandes(demandes);
    sauvegarderOperations(pileOp);
    sauvegarderPlans(plans);
}

void libererTout(void) {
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

//Menu 1 Equipement 
void menuEquipements(void) {
    int choix = -1;
    effacerEcran();
    while (!finEntree && choix != 0) {
        printf("\n  +--------------------------------------------------------+\n");
        printf("  |                      EQUIPEMENTS                       |\n");
        printf("  +--------------------------------------------------------+\n");
        printf("  |  1. Ajouter                                            |\n");
        printf("  |  2. Supprimer                                          |\n");
        printf("  |  3. Afficher le parc                                   |\n");
        printf("  |  4. Fiche d'un equipement                              |\n");
        printf("  |  5. Changer l'etat                                     |\n");
        printf("  |  0. Retour                                             |\n");
        printf("  +--------------------------------------------------------+\n\n");
        choix = lireEntierEntre("Choix : ", 0, 5);
        effacerEcran();
        if (choix == 1) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                 AJOUTER UN EQUIPEMENT                  |\n");
            printf("  +--------------------------------------------------------+\n\n");
            char nom[50], type[30], loc[50];
            lireTexte("Nom : ", nom, 50);
            lireTexte("Type : ", type, 30);
            lireTexte("Localisation : ", loc, 50);
            int crit = lireEntierEntre("Criticite (1-5) : ", 1, 5);
            Date mes = lireDate("Date de mise en service (jj mm aaaa) : ");
            Date aucune = {0, 0, 0};
            if (finEntree) { //chech for end of file (protection contre les loops infini)
                return;
            }
            int id = genererIdEquipement(parc);
            parc = ajouterEquipement(parc, creerEquipement(id, nom, type, loc, crit, EN_SERVICE, mes, aucune, 0));
            printf("\n  [OK] Equipement ajoute avec l'ID #%d.\n", id);
            sauvegarderTout();
            attendreRetour();
        } else if (choix == 2) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                SUPPRIMER UN EQUIPEMENT                 |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int id = lireEntier("ID a supprimer : ");
            if (rechercherEquipement(parc, id) == NULL) {
                printf("\n  [!] Equipement #%d introuvable.\n", id);
            } else if (autreDemandeOuverte(demandes, id, -1)) {  // i used this simply cause my fonction chercherdemande return un noeuddemande* . so the idea is passing -1 to this fonction so it tests on all demands
                printf("\n  [!] Impossible : une demande est encore ouverte sur l'equipement #%d.\n", id);
            } else {
                parc = supprimerEquipement(parc, id);
                printf("\n  [OK] Equipement #%d supprime.\n", id);
                sauvegarderTout();
            }
            attendreRetour();
        } else if (choix == 3) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                    PARC D'EQUIPEMENTS                  |\n");
            printf("  +--------------------------------------------------------+\n\n");
            afficherParc(parc);
            attendreRetour();
        } else if (choix == 4) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                  FICHE D'UN EQUIPEMENT                 |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int id = lireEntier("ID : ");
            printf("\n");
            afficherDetailEquipement(rechercherEquipement(parc, id));
            attendreRetour();
        } else if (choix == 5) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |              CHANGER L'ETAT D'UN EQUIPEMENT            |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int id = lireEntier("ID : ");
            printf("  Etats : 0 En service | 1 En panne | 2 En maintenance | 3 Hors service\n");
            int etat = lireEntierEntre("Nouvel etat : ", 0, 3);
            if (changeretat(parc, id, (EtatEquipement)etat)) {
                printf("\n  [OK] Etat mis a jour.\n");
                sauvegarderTout();
            }
            attendreRetour();
        }
    }
}

//technician menu
void menuTechniciens(void) {
    int choix = -1;
    effacerEcran();
    while (!finEntree && choix != 0) {
        printf("\n  +--------------------------------------------------------+\n");
        printf("  |                      TECHNICIENS                       |\n");
        printf("  +--------------------------------------------------------+\n");
        printf("  |  1. Ajouter                                            |\n");
        printf("  |  2. Supprimer                                          |\n");
        printf("  |  3. Afficher tous                                      |\n");
        printf("  |  4. Changer la disponibilite                           |\n");
        printf("  |  0. Retour                                             |\n");
        printf("  +--------------------------------------------------------+\n\n");
        choix = lireEntierEntre("Choix : ", 0, 4);
        effacerEcran();
        if (choix == 1) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                 AJOUTER UN TECHNICIEN                  |\n");
            printf("  +--------------------------------------------------------+\n\n");
            Technicien t;
            lireTexte("Nom : ", t.nom, 50);
            t.specialite = lireCodePanne();
            t.chargeMax = lireEntierEntre("Charge maximale (1-10) : ", 1, 10);
            t.charge = 0;
            t.disponible = 1;
            if (finEntree) { // meme pour equipment (protection)
                return;
            }
            t.id = genererIdTechnicien(techs);
            techs = ajouterTechnicien(techs, t);
            printf("\n  [OK] Technicien ajoute avec l'ID #%d.\n", t.id);
            sauvegarderTout();
            attendreRetour();
        } else if (choix == 2) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                SUPPRIMER UN TECHNICIEN                 |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int id = lireEntier("ID a supprimer : ");
            noeudtech *t = rechercherTechnicien(techs, id);
            if (t == NULL) {
                printf("\n  [!] Technicien #%d introuvable.\n", id);
            } else if (t->info.charge > 0) {
                printf("\n  [!] Impossible : le technicien #%d a des interventions en cours.\n", id);
            } else {
                techs = supprimerTechnicien(techs, id);
                printf("\n  [OK] Technicien #%d supprime.\n", id);
                sauvegarderTout();
            }
            attendreRetour();
        } else if (choix == 3) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                  LISTE DES TECHNICIENS                 |\n");
            printf("  +--------------------------------------------------------+\n\n");
            affichertoutTechnicien(techs);
            attendreRetour();
        } else if (choix == 4) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |               CHANGER LA DISPONIBILITE                 |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int id = lireEntier("ID : ");
            int dispo = lireEntierEntre("0 = absent, 1 = present : ", 0, 1);
            if (changerDisponibilite(techs, id, dispo)) {
                printf("\n  [OK] Disponibilite mise a jour.\n");
                sauvegarderTout();
            }
            attendreRetour();
        }
    }
}

//demande menu
void menuDemandes(void) {
    int choix = -1;
    effacerEcran();
    while (!finEntree && choix != 0) {
        printf("\n  +--------------------------------------------------------+\n");
        printf("  |                        DEMANDES                        |\n");
        printf("  +--------------------------------------------------------+\n");
        printf("  |  1. Creer une demande                                  |\n");
        printf("  |  2. Annuler une demande                                |\n");
        printf("  |  3. Afficher la file de priorite                       |\n");
        printf("  |  4. Afficher toutes les demandes                       |\n");
        printf("  |  5. Detail d'une demande                               |\n");
        printf("  |  0. Retour                                             |\n");
        printf("  +--------------------------------------------------------+\n\n");
        choix = lireEntierEntre("Choix : ", 0, 5);
        effacerEcran();
        if (choix == 1) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                    CREER UNE DEMANDE                   |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int idEq = lireEntier("ID de l'equipement : ");
            CodePanne code = lireCodePanne();
            int grav = lireEntierEntre("Gravite (1-5) : ", 1, 5);
            char desc[200];
            lireTexte("Description : ", desc, 200);
            if (finEntree) { // protection
                return;
            }
            printf("\n");
            Demande *d = creerDemande(parc, &demandes, &fp, idEq, code, grav, desc, aujourdhui);
            if (d != NULL) {
                afficherdemande(d);
                sauvegarderTout();
            }
            attendreRetour();
        } else if (choix == 2) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                   ANNULER UNE DEMANDE                  |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int id = lireEntier("ID de la demande : ");
            if (annulerDemande(demandes, &fp, parc, id)) {
                printf("\n  [OK] Demande #%d annulee.\n", id);
                sauvegarderTout();
            }
            attendreRetour();
        } else if (choix == 3) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                    FILE DE PRIORITE                    |\n");
            printf("  +--------------------------------------------------------+\n\n");
            if (consulterProchaine(&fp) == NULL) {
                printf("  La file de priorite est vide.\n");
            } else {
                afficherFilePriorite(&fp);
            }
            attendreRetour();
        } else if (choix == 4) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                   TOUTES LES DEMANDES                  |\n");
            printf("  +--------------------------------------------------------+\n\n");
            afficherToutesDemandes(demandes);
            attendreRetour();
        } else if (choix == 5) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                  DETAIL D'UNE DEMANDE                  |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int id = lireEntier("ID de la demande : ");
            noeuddemande *nd = rechercherDemande(demandes, id);
            printf("\n");
            if (nd == NULL) {
                printf("  [!] Demande #%d introuvable.\n", id);
            } else {
                afficherdemande(nd->demande);
            }
            attendreRetour();
        }
    }
}

//intervension menu
void menuInterventions(void) {
    int choix = -1;
    effacerEcran();
    while (!finEntree && choix != 0) {
        printf("\n  +--------------------------------------------------------+\n");
        printf("  |                     INTERVENTIONS                      |\n");
        printf("  +--------------------------------------------------------+\n");
        printf("  |  1. Demarrer la prochaine intervention                 |\n");
        printf("  |  2. Cloturer une intervention                          |\n");
        printf("  |  3. Interventions en cours                             |\n");
        printf("  |  4. Toutes les interventions                           |\n");
        printf("  |  0. Retour                                             |\n");
        printf("  +--------------------------------------------------------+\n\n");
        choix = lireEntierEntre("Choix : ", 0, 4);
        effacerEcran();
        if (choix == 1) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |           DEMARRER LA PROCHAINE INTERVENTION           |\n");
            printf("  +--------------------------------------------------------+\n\n");
            if (demarrerIntervention(&fp, techs, parc, pileOp, genererIdOperation(pileOp), aujourdhui) != NULL) {
                sauvegarderTout();
            }
            attendreRetour();
        } else if (choix == 2) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                CLOTURER UNE INTERVENTION               |\n");
            printf("  +--------------------------------------------------------+\n\n");
            AfficherOperationsEnCours(pileOp);
            printf("\n");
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
            attendreRetour();
        } else if (choix == 3) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                 INTERVENTIONS EN COURS                 |\n");
            printf("  +--------------------------------------------------------+\n\n");
            AfficherOperationsEnCours(pileOp);
            attendreRetour();
        } else if (choix == 4) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                TOUTES LES INTERVENTIONS                |\n");
            printf("  +--------------------------------------------------------+\n\n");
            AfficherToutOperation(pileOp);
            attendreRetour();
        }
    }
}

//retard et escalader menu
void menuRetards(void) {
    int choix = -1;
    effacerEcran();
    while (!finEntree && choix != 0) {
        printf("\n  +--------------------------------------------------------+\n");
        printf("  |                   RETARDS ET ESCALADE                  |\n");
        printf("  +--------------------------------------------------------+\n");
        printf("  |  1. Escalader les demandes en retard                   |\n");
        printf("  |  2. Lister les demandes en retard                      |\n");
        printf("  |  0. Retour                                             |\n");
        printf("  +--------------------------------------------------------+\n\n");
        choix = lireEntierEntre("Choix : ", 0, 2);
        effacerEcran();
        if (choix == 1) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |             ESCALADE DES DEMANDES EN RETARD            |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int n = escaladerDemandes(&fp, demandes, aujourdhui);
            printf("  %d demande(s) escaladee(s).\n", n);
            if (n > 0) {
                sauvegarderTout();
            }
            attendreRetour();
        } else if (choix == 2) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                   DEMANDES EN RETARD                   |\n");
            printf("  +--------------------------------------------------------+\n\n");
            listerEnRetard(demandes, aujourdhui);
            attendreRetour();
        }
    }
}

//maintenance prevemtive menu
void menuPreventif(void) {
    int choix = -1;
    effacerEcran();
    while (!finEntree && choix != 0) {
        printf("\n  +--------------------------------------------------------+\n");
        printf("  |                MAINTENANCE PREVENTIVE                  |\n");
        printf("  +--------------------------------------------------------+\n");
        printf("  |  1. Ajouter / modifier un plan                         |\n");
        printf("  |  2. Afficher les plans                                 |\n");
        printf("  |  3. Generer les plans automatiquement (MTBF)           |\n");
        printf("  |  4. Diagnostic predictif d'un equipement               |\n");
        printf("  |  5. MTBF d'un equipement                               |\n");
        printf("  |  6. Pannes recurrentes d'un equipement                 |\n");
        printf("  |  7. Trier le parc par MTBF                             |\n");
        printf("  |  0. Retour                                             |\n");
        printf("  +--------------------------------------------------------+\n\n");
        choix = lireEntierEntre("Choix : ", 0, 7);
        effacerEcran();
        if (choix == 1) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                AJOUTER UN PLAN PREVENTIF               |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int idEq = lireEntier("ID de l'equipement : ");
            Equipement *eq = rechercherEquipement(parc, idEq);
            if (eq == NULL) {
                printf("\n  [!] Equipement #%d introuvable.\n", idEq);
            } else {
                int reco = calculerFrequencePredictive(pileOp, demandes, eq);
                if (reco > 0) {
                    printf("  -> Frequence predictive recommandee : %d jours\n\n", reco);
                }
                int freq = lireEntierEntre("Frequence (jours, 1-365) : ", 1, 365);
                plans = ajouterPlan(plans, idEq, freq, aujourdhui);
                printf("\n  [OK] Plan enregistre (prochaine dans %d jours).\n", freq);
                sauvegarderTout();
            }
            attendreRetour();
        } else if (choix == 2) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                    PLANS PREVENTIFS                    |\n");
            printf("  +--------------------------------------------------------+\n\n");
            afficherPlans(plans, aujourdhui);
            attendreRetour();
        } else if (choix == 3) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |          GENERATION AUTO DES PLANS (PREDICTIF)         |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int n = genererPlansAutoMTBF(&plans, parc, pileOp, demandes, aujourdhui);
            printf("  %d nouveau(x) plan(s) preventif(s) genere(s).\n", n);
            sauvegarderTout();
            attendreRetour();
        } else if (choix == 4) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |           DIAGNOSTIC PREDICTIF EQUIPEMENT              |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int idEq = lireEntier("ID de l'equipement : ");
            Equipement *eq = rechercherEquipement(parc, idEq);
            if (eq == NULL) {
                printf("\n  [!] Equipement #%d introuvable.\n", idEq);
            } else {
                float mtbf = calculerMTBF(pileOp, idEq);
                int freq = calculerFrequencePredictive(pileOp, demandes, eq);
                printf("  Equipement : %s (Criticite : %d/5)\n", eq->nom, eq->criticite);
                if (mtbf < 0) {
                    printf("  Historique insuffisant (moins de 2 pannes) pour le calcul predictif.\n");
                } else {
                    printf("  MTBF actuel          : %.1f jours\n", mtbf);
                    for (int c = 0; c <= 4; c++) {
                        if (detecterRecurrences(pileOp, idEq, (CodePanne)c)) {
                            float gmoy = calculerGraviteMoyenne(pileOp, demandes, idEq, (CodePanne)c);
                            printf("  Panne recurrente     : %s (%d fois, gravite moy. %.1f/5)\n",
                                   CodePannetotext((CodePanne)c), compterPannes(pileOp, idEq, (CodePanne)c), gmoy);
                        }
                    }
                    printf("  Frequence conseille  : tous les %d jours\n", freq);
                }
            }
            attendreRetour();
        } else if (choix == 5) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                  MTBF D'UN EQUIPEMENT                  |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int idEq = lireEntier("ID de l'equipement : ");
            float mtbf = calculerMTBF(pileOp, idEq);
            printf("\n");
            if (mtbf < 0) {
                printf("  Pas assez d'interventions pour calculer le MTBF (au moins 2).\n");
            } else if (mtbf == 0.0f) {
                printf("  MTBF de l'equipement #%d : 0 jour (pannes le meme jour)\n", idEq);
            } else {
                printf("  MTBF de l'equipement #%d : %.1f jours\n", idEq, mtbf);
            }
            attendreRetour();
        } else if (choix == 6) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |             PANNES RECURRENTES EQUIPEMENT              |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int idEq = lireEntier("ID de l'equipement : ");
            CodePanne code = lireCodePanne();
            int n = compterPannes(pileOp, idEq, code);
            printf("\n  %d intervention(s) %s sur l'equipement #%d", n, CodePannetotext(code), idEq);
            if (detecterRecurrences(pileOp, idEq, code)) {
                printf("  -> PANNE RECURRENTE");
            }
            printf("\n");
            attendreRetour();
        } else if (choix == 7) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                 PARC TRIE PAR MTBF                     |\n");
            printf("  +--------------------------------------------------------+\n\n");
            parc = trierParMTBF(parc, pileOp);
            noeudeq *aux = parc;
            printf("  Parc trie par MTBF croissant (les moins fiables d'abord) :\n");
            while (aux != NULL) {
                float m = calculerMTBF(pileOp, aux->data.id);
                if (m < 0) {
                    printf("    #%d %-20s MTBF = pas assez de donnees\n", aux->data.id, aux->data.nom);
                } else {
                    printf("    #%d %-20s MTBF = %.1f j\n", aux->data.id, aux->data.nom, m);
                }
                aux = aux->suivant;
            }
            sauvegarderTout();
            attendreRetour();
        }
    }
}

//stat/historique menu
void menuStatistiques(void) {
    int choix = -1;
    effacerEcran();
    while (!finEntree && choix != 0) {
        printf("\n  +--------------------------------------------------------+\n");
        printf("  |                      STATISTIQUES                      |\n");
        printf("  +--------------------------------------------------------+\n");
        printf("  |  1. Tableau de bord                                    |\n");
        printf("  |  2. Historique d'un equipement                         |\n");
        printf("  |  3. Historique des interventions                       |\n");
        printf("  |  4. Classement des equipements par cout                |\n");
        printf("  |  5. Interventions par priorite                         |\n");
        printf("  |  0. Retour                                             |\n");
        printf("  +--------------------------------------------------------+\n\n");
        choix = lireEntierEntre("Choix : ", 0, 5);
        effacerEcran();
        if (choix == 1) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |                    TABLEAU DE BORD                     |\n");
            printf("  +--------------------------------------------------------+\n\n");
            afficherTableauDeBord(pileOp, parc, demandes);
            attendreRetour();
        } else if (choix == 2) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |               HISTORIQUE D'UN EQUIPEMENT               |\n");
            printf("  +--------------------------------------------------------+\n\n");
            int idEq = lireEntier("ID de l'equipement : ");
            printf("\n");
            historiqueEquipement(pileOp, parc, idEq);
            attendreRetour();
        } else if (choix == 3) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |              HISTORIQUE DES INTERVENTIONS              |\n");
            printf("  +--------------------------------------------------------+\n\n");
            afficherHistoriqueOperation(pileOp);
            attendreRetour();
        } else if (choix == 4) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |          CLASSEMENT DES EQUIPEMENTS PAR COUT           |\n");
            printf("  +--------------------------------------------------------+\n\n");
            classementEquipementsParCout(parc, pileOp);
            attendreRetour();
        } else if (choix == 5) {
            printf("\n  +--------------------------------------------------------+\n");
            printf("  |              INTERVENTIONS PAR PRIORITE                |\n");
            printf("  +--------------------------------------------------------+\n\n");
            interventionsParPriorite(pileOp, demandes);
            attendreRetour();
        }
    }
}

//home pagee 
int main(void) {
    effacerEcran();
    printf("\n  +========================================================+\n");
    printf("  |         GESTION DES INTERVENTIONS DE MAINTENANCE         |\n");
    printf("  +========================================================+\n\n");
    aujourdhui = lireDate("Date du jour (jj mm aaaa) : ");

    parc     = chargerEquipements();
    techs    = chargerTechniciens();
    demandes = chargerDemandes();
    initialiserFilePriorite(&fp);
    reconstruireFile(&fp, demandes);
    pileOp   = chargerOperations();
    plans    = chargerPlans();

 // automatic fonction calls on every execution
    int nbEscalades   = escaladerDemandes(&fp, demandes, aujourdhui);
    int nbPreventives = genererPreventives(plans, parc, &demandes, &fp, aujourdhui);
    printf("\n  Au demarrage : %d demande(s) escaladee(s), %d demande(s) preventive(s) generee(s).\n",
           nbEscalades, nbPreventives);
    sauvegarderTout();
    attendreRetour();

    int choix = -1;
    while (!finEntree && choix != 0) {
        printf("\n  +========================================================+\n");
        printf("  |  MENU PRINCIPAL                   Date : %02d/%02d/%04d    |\n",
               aujourdhui.jour, aujourdhui.mois, aujourdhui.annee);
        printf("  +========================================================+\n");
        printf("  |  1. Equipements                                        |\n");
        printf("  |  2. Techniciens                                        |\n");
        printf("  |  3. Demandes                                           |\n");
        printf("  |  4. Interventions                                      |\n");
        printf("  |  5. Retards et escalade                                |\n");
        printf("  |  6. Maintenance preventive                             |\n");
        printf("  |  7. Statistiques                                       |\n");
        printf("  |  0. Quitter                                            |\n");
        printf("  +========================================================+\n\n");
        choix = lireEntierEntre("Choix : ", 0, 7);
        effacerEcran();
        if (choix == 1) {
            menuEquipements();
            effacerEcran();
        } else if (choix == 2) {
            menuTechniciens();
            effacerEcran();
        } else if (choix == 3) {
            menuDemandes();
            effacerEcran();
        } else if (choix == 4) {
            menuInterventions();
            effacerEcran();
        } else if (choix == 5) {
            menuRetards();
            effacerEcran();
        } else if (choix == 6) {
            menuPreventif();
            effacerEcran();
        } else if (choix == 7) {
            menuStatistiques();
            effacerEcran();
        }
    }

    sauvegarderTout();
    libererTout();
    printf("\n  +========================================================+\n");
    printf("  |           Donnees sauvegardees. Au revoir.             |\n");
    printf("  +========================================================+\n\n");
    return 0;
}