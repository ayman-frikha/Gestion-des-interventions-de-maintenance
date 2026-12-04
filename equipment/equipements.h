#ifndef EQUIPEMENTS_H
#define EQUIPEMENTS_H
#include <stdbool.h>
#include "../types.h"

Equipement creerEquipement(int id, const char *nom, const char *type,
                           const char *localisation, int criticite,
                           EtatEquipement etat, Date miseEnService,
                           Date derniereIntervention, int nbPannes);
noeudeq *ajouterEquipement(noeudeq *noeud, Equipement eq);
noeudeq *supprimerEquipement(noeudeq *noeud, int id);
int genererIdEquipement(noeudeq *parc);
Equipement *rechercherEquipement(noeudeq *noeud, int id);
void afficherParc(noeudeq *noeud);
void afficherDetailEquipement(Equipement *eq);
char *etateq(int etat);
bool changeretat(noeudeq* noeud, int id,EtatEquipement etat);
void sauvegarderEquipements(noeudeq *noeud);
#define FICHIER_EQUIPEMENTS "equipements.dat"
noeudeq *chargerEquipements();

#endif
