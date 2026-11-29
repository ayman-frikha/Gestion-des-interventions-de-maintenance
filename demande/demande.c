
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
noeuddemande *rechercherDemande(noeuddemande *D,int id){
    noeuddemande *aux=D;
    while(aux!=NULL && id!=aux->demande->id){
        aux=aux->suivant;
    }
    return aux;
}
Demande *chercherDoublon( Demande *D,int idEquipement, CodePanne code){
    Demande *aux=D;
    while(aux!=NULL){
        if (idEquipement==aux->idEquipement && code==aux->code && (aux->statut == EN_ATTENTE || aux->statut == EN_COURS)){
            return aux;
        };
        aux=aux->suivant;
    }
    return NULL;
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