#ifndef MAINTENANCE_H
#define MAINTENANCE_H

#include "../equipment/types.h"

int compterPannes(Operation *operations, int idEquipement, CodePanne code);
bool detecterRecurrences(Operation *operations, int idEquipement, CodePanne code);
float calculerMTBF(Operation *operations, int idEquipement);
noeudeq *trierParMTBF(noeudeq *equipements, Operation *operations);
int verifierPlans(PlanPreventif *plans, Date dateActuelle);
int genererPreventives(PlanPreventif *plans, Demande **demandes, Date dateActuelle);

#endif
