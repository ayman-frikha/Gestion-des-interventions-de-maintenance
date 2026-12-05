#ifndef MAINTENANCE_H
#define MAINTENANCE_H

#include <stdbool.h>
#include "../types.h"

int compterPannes(Pile *operations, int idEquipement, CodePanne code);
bool detecterRecurrences(Pile *operations, int idEquipement, CodePanne code);
float calculerGraviteMoyenne(Pile *operations, noeuddemande *demandes, int idEquipement, CodePanne code);
int calculerFrequencePredictive(Pile *operations, noeuddemande *demandes, Equipement *eq);
float calculerMTBF(Pile *operations, int idEquipement);
noeudeq *trierParMTBF(noeudeq *equipements, Pile *operations);
int verifierPlans(PlanPreventif *plans, Date dateActuelle);
Demande *chercherDemandePreventive(noeuddemande *demandes, int idEquipement);
void avancerPlan(PlanPreventif *plan, Date dateActuelle);
PlanPreventif *ajouterPlan(PlanPreventif *plans, int idEquipement, int frequenceJours, Date debut);
void libererPlans(PlanPreventif *plans);
void afficherPlans(PlanPreventif *plans, Date aujourdhui);
#define FICHIER_PLANS "plans.txt"
void sauvegarderPlans(PlanPreventif *plans);
PlanPreventif *chargerPlans(void);
int genererPreventives(PlanPreventif *plans, noeudeq *parc, noeuddemande **demandes, FilePriorite *fp, Date dateActuelle);
int genererPlansAutoMTBF(PlanPreventif **plans, noeudeq *parc, Pile *operations, noeuddemande *demandes, Date dateActuelle);

#endif 