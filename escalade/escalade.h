#ifndef ESCALADE_H
#define ESCALADE_H
#include "../types.h"

int estBissextile(int a);
int joursEntre(Date d1, Date d2);
long dateEnJours(Date d);
int joursDansMois(int mois, int annee);
Date lendemain(Date d);
Date calculerEcheance(Date dateDemande, Priorite p);
int escaladerDemandes(FilePriorite *fp, noeuddemande *listeDemandes, Date aujourdhui);
int listerEnRetard(noeuddemande *listeDemandes, Date aujourdhui);
#endif