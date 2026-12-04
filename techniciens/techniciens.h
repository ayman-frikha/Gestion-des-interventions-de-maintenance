#ifndef TECHNICIENS_H
#define TECHNICIENS_H
#include <stdbool.h>
#include "../types.h"

noeudtech *ajouterTechnicien(noeudtech *noeud, Technicien tech);
void afficherTechnicien(Technicien *tech);
void affichertoutTechnicien(noeudtech* tech);
noeudtech *supprimerTechnicien(noeudtech *noeud, int id);
int genererIdTechnicien(noeudtech *listeTech);
noeudtech *rechercherTechnicien(noeudtech *noeud, int id);
noeudtech *recommanderTechnicien(noeudtech *noeud, CodePanne specialite);
bool changerDisponibilite(noeudtech *listeTech, int id, int disponible);
void incrementerCharge(noeudtech *noeud, int id);
void decrementerCharge(noeudtech *noeud, int id);
operationnoeud* ChercherOperation(Pile* p, int id);
void AfficherDetailOperation(Operation *op);
void AfficherOperationsEnCours(Pile *p);
void AfficherToutOperation(Pile* p);
Pile* pileinit();
bool pileestvide(Pile* p);
Pile* empiler(Pile* p,Operation op);
Operation* depiler(Pile* p);
void libererpile(Pile* p);
int genererIdOperation(Pile *p);
operationnoeud *demarrerIntervention(FilePriorite *fp,noeudtech *listeTech,noeudeq *listeEquip,Pile *pileOp,int nouvelIdOp,Date dateDebut);
bool cloturerIntervention(Pile *pileOp,noeuddemande *listeDemandes,noeudtech *listeTech,noeudeq *listeEquip,int idOp,Date dateFin,float duree,float cout,const char *rapport);
#define FICHIER_TECHNICIENS "techniciens.txt"
void sauvegarderTechniciens(noeudtech *listeTech);
noeudtech *chargerTechniciens(void);
#define FICHIER_OPERATIONS "operations.txt"
void sauvegarderOperations(Pile *p);
Pile *chargerOperations(void);

#endif