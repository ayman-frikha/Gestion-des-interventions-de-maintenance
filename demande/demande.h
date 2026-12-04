#ifndef DEMANDE_H
#define DEMANDE_H
#include <stdbool.h>
#include "../types.h"

Priorite calculerPriorite(int criticite, int gravite);
noeuddemande *rechercherDemande(noeuddemande *D,int id);
Demande* chercherDoublon(noeuddemande* tete, int idEquipement, CodePanne code);
Demande* retirerdemande(noeuddemande** D, int id);
const char* CodePannetotext(CodePanne cp);
const char* prioritetotext(Priorite p);
const char* statustotext(StatutDemande sd);
void afficherdemande(Demande* d);
int comparerDates(Date d1, Date d2);
int genererId(noeuddemande *listeDemandes);
Demande *creerDemande(noeudeq *parc, noeuddemande **listeDemandes, FilePriorite *fp,
                      int idEquipement, CodePanne code, int gravite,
                      const char *description, Date dateDemande);
bool autreDemandeOuverte(noeuddemande *liste, int idEquipement, int idExclue);
bool autreDemandeAvecStatut(noeuddemande *liste, int idEquipement, int idExclue, StatutDemande statut);
bool annulerDemande(noeuddemande *listeDemandes, FilePriorite *fp, noeudeq *parc, int idDemande);
void afficherToutesDemandes(noeuddemande *listeDemandes);
#define FICHIER_DEMANDES "demandes.txt"
void sauvegarderDemandes(noeuddemande *listeDemandes);
noeuddemande *chargerDemandes(void);
void ajouterDemande(noeuddemande **liste, Demande *d);
void reconstruireFile(FilePriorite *fp, noeuddemande *listeDemandes);
#endif