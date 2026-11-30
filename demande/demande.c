
#include <stdio.h>
#include <stdlib.h>
#include "demande.h"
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
    case 3: return "Anullee";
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