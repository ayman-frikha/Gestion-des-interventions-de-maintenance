#ifndef DEMANDE_H
#define DEMANDE_H
#include "../equipment/types.h"

Priorite calculerPriorite(int criticite, int gravite);
noeuddemande *rechercherDemande(noeuddemande *D,int id);
Demande *chercherDoublon( Demande *D,int idEquipement, CodePanne code);
Demande* retirerdemande(noeuddemande** D, int id);
#endif