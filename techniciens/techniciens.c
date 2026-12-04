#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include"techniciens.h"
#include"../types.h"
#include "../demande/demande.h"
#include "../file des intervention/intervention.h"
#include "../equipment/equipements.h"

const char* dispototexte(Technicien* tech){
    const char *etat;
    if (tech==NULL){
        return "Inconnu";
    }
    if (tech->disponible == 0) {
        etat = "Absent";
    } else if (tech->charge >= tech->chargeMax) {
        etat = "Sature";
    } else {
        etat = "Disponible";
    }
    return etat;
}

noeudtech *ajouterTechnicien(noeudtech *noeud, Technicien tech) {
    noeudtech *nouveau = (noeudtech *)malloc(sizeof(noeudtech));
    nouveau->info = tech;
    nouveau->suivant = noeud;
    return nouveau;
}
void afficherTechnicien(Technicien *tech) {
    if (tech == NULL) {
        printf("Technicien non trouve.\n");
        return;
    }
    const char* etat= dispototexte(tech);

    printf("ID: %d | Nom: %s | Specialite: %s | Charge: %d/%d | Etat: %s\n",
           tech->id, tech->nom, CodePannetotext(tech->specialite),
           tech->charge, tech->chargeMax, etat);
}
void affichertoutTechnicien(noeudtech* tech){
    noeudtech* aux = tech;
    if (aux==NULL){
        printf("Acune information sur les technician\n");
    }
    while (aux!=NULL){
        afficherTechnicien(&aux->info);
        aux=aux->suivant;
    }
}
noeudtech *supprimerTechnicien(noeudtech *noeud, int id) {
    noeudtech *aux = noeud;
    noeudtech *precedent = NULL;
    while (aux != NULL && aux->info.id != id) {
        precedent = aux;
        aux = aux->suivant;
    }
    if (aux == NULL) {
        return noeud;
    }
    if (precedent == NULL) {
        noeud = aux->suivant;
    } else {
        precedent->suivant = aux->suivant;
    }
    free(aux);
    return noeud;
}
int genererIdTechnicien(noeudtech *listeTech) {
    int max = 0;
    noeudtech *aux = listeTech;
    while (aux != NULL) {
        if (aux->info.id > max) {
            max = aux->info.id;
        }
        aux = aux->suivant;
    }
    return max + 1;
}

noeudtech *rechercherTechnicien(noeudtech *noeud, int id) {
    noeudtech *aux = noeud;
    while (aux != NULL && aux->info.id != id) {
        aux = aux->suivant;
    }
    return aux;
}
noeudtech *recommanderTechnicien(noeudtech* noeud, CodePanne specialite) {
    noeudtech *aux = noeud;
    noeudtech *meilleur = NULL;
    if (aux==NULL){
        printf("il n'ya pas de technicien disponible\n");
        return NULL;  
    }
    int chargeMin = 0;
    while (aux != NULL) {
        if (aux->info.disponible ==1 && aux->info.specialite == specialite && aux->info.charge < aux->info.chargeMax) {
            if (meilleur==NULL || aux->info.charge <= chargeMin)
            {
                chargeMin = aux->info.charge;
                meilleur = aux;
            }     
        }
        aux = aux->suivant;
    }
    return meilleur;
}
void incrementerCharge(noeudtech *noeud, int id) {
    noeudtech* tech = rechercherTechnicien(noeud, id);
    if (tech != NULL) {
        tech->info.charge++;
    }
}
void decrementerCharge(noeudtech *noeud, int id) {
    noeudtech* tech = rechercherTechnicien(noeud, id);
    if (tech != NULL && tech->info.charge > 0) {
        tech->info.charge--;
    }
}
operationnoeud* ChercherOperation(Pile* p, int id) {
    if (pileestvide(p)) {
        return NULL;
    }
    operationnoeud* aux = p->sommet;
    while (aux != NULL && aux->data.id != id) {
        aux = aux->suivant;
    }
    return aux;
}
void AfficherDetailOperation(Operation *op) {
    if (op == NULL) {
        printf("Operation inexistante.\n");
        return;
    }

    printf("  +-------------------------------------------------------------\n");
    printf("  | Op #%d  [Demande #%d | Equip #%d | Tech #%d | %s]\n",
           op->id, op->idDemande, op->idEquipement, op->idTechnicien,
           CodePannetotext(op->code));

    if (op->fin.annee == 0) {
        printf("  | Debut : %d/%d/%d  |  Statut : En cours\n",
               op->debut.jour, op->debut.mois, op->debut.annee);
    } else {
        printf("  | Periode : %d/%d/%d -> %d/%d/%d  |  Duree : %fh  |  Cout : %f DT\n",
               op->debut.jour, op->debut.mois, op->debut.annee,
               op->fin.jour, op->fin.mois, op->fin.annee,
               op->duree, op->cout);
    }

    printf("  | Rapport : %s\n", op->rapport);
    printf("  +-------------------------------------------------------------\n");
}
void AfficherOperationsEnCours(Pile *p) {    //showing what operations are going
    if (p == NULL || p->sommet == NULL) {
        printf("Aucune operation en cours.\n");
        return;
    }

    operationnoeud *aux = p->sommet;
    int compteur = 0;

    while (aux != NULL) {
        if (aux->data.fin.annee == 0) {
            AfficherDetailOperation(&aux->data);
            compteur++;
        }
        aux = aux->suivant;
    }

    if (compteur == 0) {
        printf("Aucune operation en cours.\n");
    }
}



void AfficherToutOperation(Pile* p){       //this just utilized for showing the technician what operations are there ended or going
    if (p==NULL || p->sommet == NULL){
        printf("Acune Operation existe.\n");
        return;
    }
    operationnoeud* aux = p->sommet;
    while (aux !=NULL){
        AfficherDetailOperation(&aux->data);
        aux= aux->suivant;

    }
}
//Partie pour les fonction principale de la pile des operation

Pile* pileinit(){
    Pile *p = (Pile *)malloc(sizeof(Pile));
    p->taille=0;
    p->sommet=NULL;
    return p;
}
bool pileestvide(Pile* p){
    if (p==NULL || p->sommet==NULL){
        return true;
    }
    return false;
}
Pile* empiler(Pile* p,Operation op){
    if (p==NULL){
        return NULL;
    }
    operationnoeud* nov= (operationnoeud*)malloc(sizeof(operationnoeud));
    nov->data=op;
    nov->suivant=p->sommet;
    p->sommet=nov;
    p->taille++;
    return p;
}
Operation* depiler(Pile* p){
    if (p==NULL){
        return NULL;
    }
    if (p->sommet==NULL){
        return NULL;
    }
    operationnoeud* aux=p->sommet;
    Operation* pointeurdata = (Operation*)malloc(sizeof(Operation));
    *pointeurdata=p->sommet->data;
    p->sommet=aux->suivant;
    p->taille--;
    free(aux);
    return pointeurdata;
}
void libererpile(Pile* p){
    if (p==NULL){
        return;
    }
    while (!pileestvide(p)){
        Operation* op = depiler(p);
        free(op);
    }
    free(p);
}
//.

operationnoeud *demarrerIntervention(FilePriorite *fp,noeudtech *listeTech,noeudeq *listeEquip,Pile *pileOp,int nouvelIdOp,Date dateDebut) {
    if (pileOp == NULL) {
        printf("Erreur : pile des operations non initialisee.\n");
        return NULL;
    }
    if (fp == NULL || consulterProchaine(fp) == NULL) {
        printf("Aucune demande en attente dans la file prioritaire.\n");
        return NULL;
    }
    if (listeTech == NULL) {
        printf("Aucun technicien enregistre.\n");
        return NULL;
    }

    /* Parcours des 4 niveaux (CRITIQUE -> BASSE), puis de chaque niveau dans l'ordre :
       on prend la premiere demande pour laquelle un technicien est disponible. */
    Demande *d = NULL;
    noeudtech *tech = NULL;
    int i = 0;
    while (i < 4 && d == NULL) {
        noeuddemande *aux = fp->niveaux[i].tete;
        while (aux != NULL && d == NULL) {
            Demande *candidate = aux->demande;
            noeudtech *t = recommanderTechnicien(listeTech, candidate->code);
            if (t == NULL) {
                printf("[ATTENTE] Demande #%d (%s) : aucun technicien %s disponible.\n",
                       candidate->id, prioritetotext(candidate->priorite), CodePannetotext(candidate->code));
            } else if (comparerDates(dateDebut, candidate->dateDemande) < 0) {
                printf("[ATTENTE] Demande #%d : la date de debut est anterieure a la date de la demande.\n",
                       candidate->id);
            } else {
                d = candidate;
                tech = t;
            }
            aux = aux->suivant;
        }
        i++;
    }

    if (d == NULL) {
        printf("Aucune demande ne peut demarrer pour le moment.\n");
        return NULL;
    }

    if (comparerDates(dateDebut, d->echeance) > 0) {
        printf("[ALERTE RETARD] La demande #%d a deja depasse son echeance (%d/%d/%d) !\n",
               d->id, d->echeance.jour, d->echeance.mois, d->echeance.annee);
    }

    retirerDemandeDeLaFile(fp, d->id);

    d->statut = EN_COURS;
    changeretat(listeEquip, d->idEquipement, EN_MAINTENANCE);
    incrementerCharge(listeTech, tech->info.id);

    Operation op;
    op.id = nouvelIdOp;
    op.idDemande = d->id;
    op.idEquipement = d->idEquipement;
    op.idTechnicien = tech->info.id;
    op.debut = dateDebut;
    op.fin.annee = 0;
    op.fin.mois = 0;
    op.fin.jour = 0;
    op.duree = 0.0f;
    op.cout = 0.0f;
    op.code = d->code;
    strcpy(op.rapport, "Intervention en cours");
    
    empiler(pileOp, op);

    printf("Intervention #%d demarree : Demande #%d -> Technicien %s (ID %d).\n",
           op.id, d->id, tech->info.nom, tech->info.id);

    return pileOp->sommet;
}
bool cloturerIntervention(Pile *pileOp,noeuddemande *listeDemandes,noeudtech *listeTech,noeudeq *listeEquip,int idOp,Date dateFin,float duree,float cout,const char *rapport) {
    operationnoeud *noeudOp = ChercherOperation(pileOp, idOp);
    if (noeudOp == NULL) {
        printf("Erreur : operation #%d introuvable.\n", idOp);
        return false;
    }

    Operation *op = &noeudOp->data;
    if (op->fin.annee != 0) {
        printf("Erreur : l'operation #%d est deja cloturee.\n", idOp);
        return false;
    }

    if (comparerDates(dateFin, op->debut) < 0) {
        printf("Erreur : la date de fin (%d/%d/%d) est anterieure au debut (%d/%d/%d).\n",
               dateFin.jour, dateFin.mois, dateFin.annee,
               op->debut.jour, op->debut.mois, op->debut.annee);
        return false;
    }
    op->fin = dateFin;
    op->duree = duree;
    op->cout = cout;
    if (rapport != NULL && strlen(rapport) > 0) {
        strcpy(op->rapport, rapport);
    }
    noeuddemande *nd = rechercherDemande(listeDemandes, op->idDemande);
    if (nd != NULL && nd->demande != NULL) {
        nd->demande->statut = TERMINEE;
    }
    Equipement *eq = rechercherEquipement(listeEquip, op->idEquipement);
    if (eq != NULL) {
        eq->derniereIntervention = dateFin;
        if (autreDemandeAvecStatut(listeDemandes, op->idEquipement, op->idDemande, EN_COURS))
            eq->etat = EN_MAINTENANCE;      /* un autre technicien travaille encore dessus */
        else if (autreDemandeAvecStatut(listeDemandes, op->idEquipement, op->idDemande, EN_ATTENTE))
            eq->etat = EN_PANNE;            /* une autre panne attend encore */
        else
            eq->etat = EN_SERVICE;
    }
    decrementerCharge(listeTech, op->idTechnicien);

    printf("Intervention #%d cloturee avec succes (Duree: %f, Cout: %f DT).\n",
           op->id, op->duree, op->cout);
    return true;
}

void sauvegarderOperations(Pile *p) {
    FILE *f = fopen(FICHIER_OPERATIONS, "w");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return;
    }

    if (p != NULL) {
        operationnoeud *aux = p->sommet;
        while (aux != NULL) {
            Operation op = aux->data;
            fprintf(f, "%d|%d|%d|%d|%d|%d %d %d|%d %d %d|%f|%f|%s\n",
                    op.id, op.idDemande, op.idEquipement, op.idTechnicien,
                    op.code,
                    op.debut.jour, op.debut.mois, op.debut.annee,
                    op.fin.jour, op.fin.mois, op.fin.annee,
                    op.duree, op.cout, op.rapport);
            aux = aux->suivant;
        }
    }

    fclose(f);
}

Pile *chargerOperations(void) {
    Pile *p = pileinit();
    FILE *f = fopen(FICHIER_OPERATIONS, "r");
    if (f == NULL) {
        return p; 
    }

    Pile *temp = pileinit();
    Operation op;
    int code;

    while (fscanf(f, "%d|%d|%d|%d|%d|%d %d %d|%d %d %d|%f|%f|%199[^\n]\n",
                  &op.id, &op.idDemande, &op.idEquipement, &op.idTechnicien,
                  &code,
                  &op.debut.jour, &op.debut.mois, &op.debut.annee,
                  &op.fin.jour, &op.fin.mois, &op.fin.annee,
                  &op.duree, &op.cout, op.rapport) == 14) {
        op.code = (CodePanne)code;
        empiler(temp, op);
    }

    fclose(f);

    while (!pileestvide(temp)) {
        Operation *top = depiler(temp);
        if (top != NULL) {
            empiler(p, *top);
            free(top);
        }
    }
    libererpile(temp);

    return p;
}

void sauvegarderTechniciens(noeudtech *listeTech) {
    FILE *f = fopen(FICHIER_TECHNICIENS, "w");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return;
    }

    noeudtech *aux = listeTech;
    while (aux != NULL) {
        Technicien t = aux->info;
        fprintf(f, "%d|%s|%d|%d|%d|%d\n",
                t.id, t.nom, (int)t.specialite, t.charge, t.chargeMax, t.disponible);
        aux = aux->suivant;
    }

    fclose(f);
}

noeudtech *chargerTechniciens(void) {
    FILE *f = fopen(FICHIER_TECHNICIENS, "r");
    if (f == NULL) {
        return NULL;
    }

    noeudtech *tete = NULL;
    noeudtech *queue = NULL;
    Technicien t;
    int specialite;

    while (fscanf(f, "%d|%49[^|]|%d|%d|%d|%d\n",
                  &t.id, t.nom, &specialite, &t.charge, &t.chargeMax, &t.disponible) == 6) {
        t.specialite = (CodePanne)specialite;
        noeudtech *nouveau = (noeudtech *)malloc(sizeof(noeudtech));
        nouveau->info = t;
        nouveau->suivant = NULL;
        if (tete == NULL) {
            tete = nouveau;
        } else {
            queue->suivant = nouveau;
        }
        queue = nouveau;
    }

    fclose(f);
    return tete;
}

int genererIdOperation(Pile *p) {
    int max = 0;
    if (p == NULL) {
        return 1;
    }
    operationnoeud *aux = p->sommet;
    while (aux != NULL) {
        if (aux->data.id > max) {
            max = aux->data.id;
        }
        aux = aux->suivant;
    }
    return max + 1;
}

bool changerDisponibilite(noeudtech *listeTech, int id, int disponible) {
    noeudtech *t = rechercherTechnicien(listeTech, id);
    if (t == NULL) {
        printf("Technicien #%d introuvable.\n", id);
        return false;
    }
    if (disponible != 0 && disponible != 1) {
        printf("Valeur invalide (0 = absent, 1 = present).\n");
        return false;
    }
    t->info.disponible = disponible;
    return true;
}
