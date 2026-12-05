#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "demande.h"
#include "../escalade/escalade.h"
#include "../file des intervention/intervention.h"
#include "../equipment/equipements.h"

Priorite calculerPriorite(int criticite, int gravite) {
    int score = criticite * gravite;   

    if (score >= 15) return CRITIQUE;
    if (score >= 8)  return HAUTE;
    if (score >= 4)  return MOYENNE;
    return BASSE;
} 
const char* CodePannetotext(CodePanne cp){
    switch (cp)
    {
    case 0: return "Electrique";
    case 1: return "Mecanique";
    case 2: return "Hydraulique";
    case 3: return "Logiciel";
    case 4: return "Autre";
    case 5: return "PREVENTIVE";
    default: return "Inconnu";
    }
}
const char* prioritetotext(Priorite p){
    switch (p)
    {
    case 0: return "Critique";
    case 1: return "Haute";
    case 2: return "Moyenne";
    case 3: return "Basse";
    default: return "Inconnu";
    }
}
const char* statustotext(StatutDemande sd){
    switch (sd)
    {
    case 0: return "En_Attente";
    case 1: return "En_Cours";
    case 2: return "Terminee";
    case 3: return "Annulee";
    default: return "Inconnu";
    }
}
int comparerDates(Date d1, Date d2) {
    if (d1.annee != d2.annee) return d1.annee - d2.annee;
    if (d1.mois != d2.mois)   return d1.mois - d2.mois;
    return d1.jour - d2.jour;
}
noeuddemande *rechercherDemande(noeuddemande *D,int id){
    noeuddemande *aux=D;
    while(aux!=NULL && id!=aux->demande->id){
        aux=aux->suivant;
    }
    return aux;
}
Demande* chercherDoublon(noeuddemande* tete, int idEquipement, CodePanne code) {
    noeuddemande* aux = tete;
    while (aux != NULL) {
        if (aux->demande != NULL && aux->demande->idEquipement == idEquipement && aux->demande->code == code && (aux->demande->statut == EN_ATTENTE || aux->demande->statut == EN_COURS)) {
            return aux->demande;
        }
        aux = aux->suivant;
    }
    return NULL;
}

void afficherdemande(Demande* d){
    if (d==NULL){
        printf("Demande n'existe pas");
        return;
    }
    printf("==================================================\n");
    printf("Demande #%d | Equipement #%d\n", d->id, d->idEquipement);
    printf("--------------------------------------------------\n");
    printf("Description   : %s\n", d->description);
    printf("Code panne    : %s\n", CodePannetotext(d->code));
    printf("Gravite       : %d\n", d->gravite);
    printf("Priorite      : %s\n", prioritetotext(d->priorite));
    printf("Statut        : %s\n", statustotext(d->statut));
    printf("Signalements  : %d\n", d->nbSignalements);
    printf("Date demande  : %d/%d/%d\n", d->dateDemande.jour, d->dateDemande.mois, d->dateDemande.annee);
    printf("Echeance      : %d/%d/%d\n", d->echeance.jour, d->echeance.mois, d->echeance.annee);
    printf("==================================================\n");  
    
}

Demande* retirerdemande(noeuddemande** D, int id){
    noeuddemande* aux = *D;
    noeuddemande* prec =NULL;

    while (aux!=NULL && aux->demande->id!=id){
        prec = aux;
        aux= aux->suivant;
    }
    if (aux==NULL){
        return NULL;
    }
    if (prec==NULL){
        *D=aux->suivant;
    }else{
        prec->suivant = aux->suivant;  
    }

    Demande* dem = aux->demande;
    free(aux);
    return dem;
 
}
int genererId(noeuddemande *listeDemandes)
{
    int max = 0;
    noeuddemande *aux = listeDemandes;
    while (aux != NULL) {
        if (aux->demande != NULL && aux->demande->id > max)
            max = aux->demande->id;
        aux = aux->suivant;
    }
    return max + 1;
}

Demande *creerDemande(noeudeq *parc, noeuddemande **listeDemandes, FilePriorite *fp,
                      int idEquipement, CodePanne code, int gravite,
                      const char *description, Date dateDemande)
{
    Equipement *E = rechercherEquipement(parc, idEquipement);
    if (E == NULL) {
        printf("Equipement %d introuvable\n", idEquipement);
        return NULL;
    }
    if (E->etat == HORS_SERVICE) {
        printf("Equipement %d hors service : demande refusee\n", idEquipement);
        return NULL;
    }

    Demande *doublon = chercherDoublon(*listeDemandes, idEquipement, code);
    if (doublon != NULL) {
        doublon->nbSignalements++;
        printf("Panne deja declaree (demande %d) : %d signalements\n",
               doublon->id, doublon->nbSignalements);
        return doublon;
    }

    Demande *D = malloc(sizeof(Demande));

    D->id = genererId(*listeDemandes);
    D->idEquipement = idEquipement;
    D->gravite = gravite;
    D->priorite = calculerPriorite(E->criticite, gravite);
    D->code = code;
    D->nbSignalements = 1;
    D->statut = EN_ATTENTE;
    D->dateDemande = dateDemande;
    D->echeance = calculerEcheance(dateDemande, D->priorite);
    strncpy(D->description, description, sizeof(D->description) - 1);
    D->description[sizeof(D->description) - 1] = '\0';

    noeuddemande *nd = malloc(sizeof(noeuddemande));
    nd->demande = D;
    nd->suivant = *listeDemandes;
    *listeDemandes = nd;

    enfilerDemande(fp, D);
    changeretat(parc, idEquipement, EN_PANNE);
    return D;
}

bool autreDemandeOuverte(noeuddemande *liste, int idEquipement, int idExclue)
{
    noeuddemande *aux = liste;
    while (aux != NULL) {
        Demande *x = aux->demande;
        if (x != NULL && x->id != idExclue && x->idEquipement == idEquipement
            && (x->statut == EN_ATTENTE || x->statut == EN_COURS))
            return true;
        aux = aux->suivant;
    }
    return false;
}

bool autreDemandeAvecStatut(noeuddemande *liste, int idEquipement, int idExclue, StatutDemande statut)
{
    noeuddemande *aux = liste;
    while (aux != NULL) {
        Demande *x = aux->demande;
        if (x != NULL && x->id != idExclue && x->idEquipement == idEquipement && x->statut == statut)
            return true;
        aux = aux->suivant;
    }
    return false;
}

bool annulerDemande(noeuddemande *listeDemandes, FilePriorite *fp, noeudeq *parc, int idDemande)
{
    noeuddemande *nd = rechercherDemande(listeDemandes, idDemande);
    if (nd == NULL || nd->demande->statut != EN_ATTENTE) {
        printf("Impossible d'annuler la demande %d\n", idDemande);
        return false;
    }
    Demande *d = nd->demande;

    retirerDemandeDeLaFile(fp, d->id);
    d->statut = ANNULEE;

    if (autreDemandeOuverte(listeDemandes, d->idEquipement, d->id))
        return true;

    Equipement *E = rechercherEquipement(parc, d->idEquipement);
    if (E != NULL && E->etat == EN_PANNE)
        E->etat = EN_SERVICE;
    return true;
}

void sauvegarderDemandes(noeuddemande *listeDemandes) {
    FILE *f = fopen(FICHIER_DEMANDES, "w");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return;
    }

    noeuddemande *aux = listeDemandes;
    while (aux != NULL) {
        if (aux->demande != NULL) {
            Demande *d = aux->demande;
            fprintf(f, "%d|%d|%d|%d|%d|%d|%d|%d %d %d|%d %d %d|%s\n",
                    d->id, d->idEquipement, d->gravite,
                    (int)d->priorite, (int)d->code,
                    d->nbSignalements, (int)d->statut,
                    d->dateDemande.jour, d->dateDemande.mois, d->dateDemande.annee,
                    d->echeance.jour, d->echeance.mois, d->echeance.annee,
                    d->description[0] != '\0' ? d->description : "-");
        }
        aux = aux->suivant;
    }

    fclose(f);
}
void ajouterDemande(noeuddemande **liste, Demande *d)
{
    noeuddemande *nd = malloc(sizeof(noeuddemande));
    nd->demande = d;
    nd->suivant = NULL;
    if (*liste == NULL) {
        *liste = nd;
    } else {
        noeuddemande *aux = *liste;
        while (aux->suivant != NULL)
            aux = aux->suivant;
        aux->suivant = nd;
    }
}

void reconstruireFile(FilePriorite *fp, noeuddemande *listeDemandes)
{
    noeuddemande *aux = listeDemandes;
    while (aux != NULL) {
        if (aux->demande != NULL && aux->demande->statut == EN_ATTENTE)
            enfilerDemande(fp, aux->demande);
        aux = aux->suivant;
    }
}

noeuddemande *chargerDemandes(void) {
    FILE *f = fopen(FICHIER_DEMANDES, "r");
    if (f == NULL) {
        return NULL;
    }

    noeuddemande *tete = NULL;
    int id, idEq, grav, prio, code, nbSig, statut;
    int dj, dm, da, ej, em, ea;
    char desc[200];

    while (fscanf(f, "%d|%d|%d|%d|%d|%d|%d|%d %d %d|%d %d %d|%199[^\n]\n",
                  &id, &idEq, &grav, &prio, &code, &nbSig, &statut,
                  &dj, &dm, &da, &ej, &em, &ea, desc) == 14) {
        Demande *d = malloc(sizeof(Demande));

        d->id = id;
        d->idEquipement = idEq;
        d->gravite = grav;
        d->priorite = (Priorite)prio;
        d->code = (CodePanne)code;
        d->nbSignalements = nbSig;
        d->statut = (StatutDemande)statut;
        d->dateDemande = (Date){dj, dm, da};
        d->echeance = (Date){ej, em, ea};
        strcpy(d->description, desc);

        ajouterDemande(&tete, d);
    }

    fclose(f);
    return tete;
}

void afficherToutesDemandes(noeuddemande *listeDemandes) {
    if (listeDemandes == NULL) {
        printf("Aucune demande enregistree.\n");
        return;
    }
    printf("  ID | Equip | Code        | Priorite | Statut     | Date       | Echeance   | Sign.\n");
    printf("-----+-------+-------------+----------+------------+------------+------------+------\n");
    noeuddemande *aux = listeDemandes;
    while (aux != NULL) {
        Demande *d = aux->demande;
        if (d != NULL) {
            printf("%4d | %5d | %-11s | %-8s | %-10s | %02d/%02d/%04d | %02d/%02d/%04d | %d\n",
                   d->id, d->idEquipement, CodePannetotext(d->code),
                   prioritetotext(d->priorite), statustotext(d->statut),
                   d->dateDemande.jour, d->dateDemande.mois, d->dateDemande.annee,
                   d->echeance.jour, d->echeance.mois, d->echeance.annee,
                   d->nbSignalements);
        }
        aux = aux->suivant;
    }
}
