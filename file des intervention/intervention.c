#include <stdio.h>
#include <stdlib.h>
#include "intervention.h"
#include "string.h"
#include "../demande/demande.h"

void initialiserFilePriorite(FilePriorite* fp) {
    for (int i = 0; i < 4; i++) {
        fp->niveaux[i].tete = NULL;
        fp->niveaux[i].queue = NULL;
        fp->niveaux[i].taille = 0;
    }
}

void libererFilePriorite(FilePriorite* fp) {
    if (fp == NULL) 
        return;
    for (int i = 0; i < 4; i++) {
        noeuddemande* aux = fp->niveaux[i].tete;
        while (aux != NULL) {
            noeuddemande *temp = aux;
            aux = aux->suivant;
            free(temp); 
        }
        fp->niveaux[i].tete = NULL;
        fp->niveaux[i].queue = NULL;
        fp->niveaux[i].taille = 0;
    }
}


void enfilerDemande(FilePriorite* fp, Demande* d) {
    if (fp == NULL || d == NULL) 
        return;
    
        if (d->statut != EN_ATTENTE) 
        return;

    if (d->priorite < 0 || d->priorite > 3) 
        return;

    File *f = &fp->niveaux[d->priorite];


    noeuddemande *verif = f->tete;
    while (verif != NULL) {
        if (verif->demande->id == d->id) 
            return;
        verif = verif->suivant;
    }

    noeuddemande *nouv = (noeuddemande *)malloc(sizeof(noeuddemande));
    nouv->demande = d;
    nouv->suivant = NULL;

    if (f->tete == NULL) {
        f->tete = nouv;
        f->queue = nouv;
    } else {
        f->queue->suivant = nouv;
        f->queue = nouv;
    }

    f->taille++;
}

Demande* defilier(File* f){
    noeuddemande* aux = f->tete;
    if (aux==NULL){
        return NULL;
    }
    Demande* d= aux->demande;
    f->tete= aux->suivant;
    free(aux);
    if (f->tete==NULL){
        f->queue=NULL;
    }
    f->taille-=1;
    return d;

}

Demande *defilerProchaine(FilePriorite* fp){
    int i=0;
    if (fp==NULL){
        return NULL;
    }

    while (i<4 && (&fp->niveaux[i])->taille==0){
        i+=1;
    }
    if (i==4){
        return NULL;
    }
    
    File* f= &fp->niveaux[i];  
    Demande* d= defilier(f);
    return d;

}
Demande* consulterProchaine(FilePriorite* fp){
    int i=0;
    if (fp==NULL){
        return NULL;
    }
    

    while ( i<4 && (&fp->niveaux[i])->taille==0){
        i+=1;
    }
    if (i==4){
        return NULL;
    }
    File* f= &fp->niveaux[i];
    return f->tete->demande;

}


bool retirerDemandeDeLaFile(FilePriorite* fp, int id){
    int i=0;
    while (i < 4 && rechercherDemande((&fp->niveaux[i])->tete , id)==NULL)
    {
        i+=1;
    }
    if (i==4){
        return false;
    }

    File* f=&fp->niveaux[i];
    Demande* D= retirerdemande(&f->tete,id);
    f->taille-=1;
    if (f->tete == NULL) {
        f->queue = NULL;
    }else{
        noeuddemande* aux= f->tete;
        while (aux->suivant!=NULL)
        {
            aux=aux->suivant;
        }
        f->queue=aux;
    }
    
        return true;

}

void afficherFilePriorite(FilePriorite* fp){
    if (fp==NULL){
        return;
    }
    
    for (int i = 0; i < 4; i++)
    {
        File* f=&fp->niveaux[i];
        noeuddemande* aux = f->tete;
        while (aux!=NULL){
            afficherdemande(aux->demande);
            aux = aux->suivant;
            
        }
        
    }
    
}
