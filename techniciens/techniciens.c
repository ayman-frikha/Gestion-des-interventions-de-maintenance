#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include"techniciens.h"
#include"../equipment/types.h"
#include "../demande/demande.h"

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
        printf("il n'ya pas de technicien disponible");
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
    noeudtech *tech = rechercherTechnicien(noeud, id);
    if (tech != NULL) {
        tech->info.charge++;
    }
}
void decrementerCharge(noeudtech *noeud, int id) {
    noeudtech *tech = rechercherTechnicien(noeud, id);
    if (tech != NULL && tech->info.charge > 0) {
        tech->info.charge--;
    }
}