#ifndef ESCALADE_H
#define ESCALADE_H
#include "../types.h"

int estbissextile(int a);
int joursentre(Date d1, Date d2);
long totaljourdate(Date d);
int joursdansmois(int mois, int annee);
Date lendemain(Date d);
Date calculerEcheance(Date dateDemande, Priorite p);
int escaladerDemandes(FilePriorite *fp, noeuddemande *listeDemandes, Date today);
int listerEnRetard(noeuddemande *listeDemandes, Date tod);
#endif