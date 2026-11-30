#ifndef TECHNICIENS_H
#define TECHNICIENS_H

#include "../equipment/types.h"

noeudtech *ajouterTechnicien(noeudtech *noeud, Technicien tech);
void afficherTechnicien(Technicien *tech);
noeudtech *supprimerTechnicien(noeudtech *noeud, int id);
noeudtech *rechercherTechnicien(noeudtech *noeud, int id);
noeudtech *recommanderTechnicien(noeudtech *noeud, CodePanne specialite);
void incrementerCharge(noeudtech *noeud, int id);
void decrementerCharge(noeudtech *noeud, int id);
Operation *demarrerIntervention(FilePriorite *fp,noeuddemande *listeDemandes,noeudtech *listeTech,noeudeq *listeEquip, Operation **listeEnCours,int nouvelIdOp,Date dateDebut);

#endif