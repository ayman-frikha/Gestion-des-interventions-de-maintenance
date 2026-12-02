#ifndef STATISTIQUES_H
#define STATISTIQUES_H

#include "../types.h"

void afficherHistoriqueOperation(Pile *p);
void historiqueEquipement(Pile* pileOp, noeudeq* parc, int idEquipement);
void interventionsParPriorite(Pile* pileOp, noeuddemande* listeDemandes);
float dureeMoyenneInterventions(Pile *pileOp);
float coutTotalInterventions(Pile *pileOp);
Equipement* equipementPlusEnPanne(noeudeq* parc);
float tauxDisponibiliteParc(noeudeq *parc);
void calculerBilanEquipement(Pile* pileOp, int idEq, float* coutOut, int* nbOut);
NoeudStatArbre* insererStatArbre(NoeudStatArbre *racine, Equipement *eq, float cout, int nbOp);
void afficherClassementDecroissant(NoeudStatArbre *racine, int* rang);
void libererStatArbre(NoeudStatArbre *racine);
void classementEquipementsParCout(noeudeq *parc, Pile *pileOp);
void afficherTableauDeBord(Pile *pileOp, noeudeq *parc, noeuddemande *listeDemandes);
#endif