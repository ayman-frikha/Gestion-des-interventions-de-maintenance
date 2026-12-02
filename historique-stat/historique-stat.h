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
#endif