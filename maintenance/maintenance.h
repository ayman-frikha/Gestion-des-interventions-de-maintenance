#ifndef MAINTENANCE_H
#define MAINTENANCE_H

#include <stdbool.h>
#include "../types.h"

int compterPannes(Pile *operations, int idEquipement, CodePanne code);
bool detecterRecurrences(Pile *operations, int idEquipement, CodePanne code);
float calculerMTBF(Pile *operations, int idEquipement);
noeudeq *trierParMTBF(noeudeq *equipements, Pile *operations);
int verifierPlans(PlanPreventif *plans, Date dateActuelle);
Demande *chercherDemandePreventive(noeuddemande *demandes, int idEquipement);
int nouvelIdDemande(noeuddemande *listeDemandes);
void avancerPlan(PlanPreventif *plan, Date dateActuelle);
int genererPreventives(PlanPreventif *plans, noeudeq *parc, noeuddemande **demandes, FilePriorite *fp, Date dateActuelle);

#endif 