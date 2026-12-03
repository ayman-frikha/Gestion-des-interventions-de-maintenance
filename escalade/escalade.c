#include <stdio.h>
#include "escalade.h"
#include <stdlib.h>
#include "../demande/demande.h"
#include "../file des intervention/intervention.h"
#include "../equipment/equipements.h"

static const int jours[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
static const int delais[4] = {1, 3, 7, 14};
int estBissextile(int a){
    return a%4==0 ; 
}
long dateEnJours(Date d){
    long total = (d.annee - 1) * 365L + (d.annee - 1) / 4;   
    for (int i = 0; i < d.mois - 1; i++)                    
        total += jours[i];
    if (d.mois > 2 && estBissextile(d.annee))                
        total += 1;
    return total + d.jour;                                   
}

int joursEntre(Date d1, Date d2){
    return (dateEnJours(d2) - dateEnJours(d1));
}
int joursDansMois(int mois, int annee){
    if (mois == 2 && estBissextile(annee))
        return 29;
    return jours[mois - 1];
}
Date lendemain(Date d){
    d.jour++;
    if (d.jour > joursDansMois(d.mois, d.annee)) {
        d.jour = 1;
        d.mois++;
        if (d.mois > 12) { 
            d.mois = 1;
            d.annee++;
        }
    }
    return d;
}
Date calculerEcheance(Date dateDemande, Priorite p){
    if (p < CRITIQUE || p > BASSE) {
        p = BASSE;
    }
    Date e = dateDemande;
    for (int i = 0; i < delais[p]; i++)
        e = lendemain(e);
    return e;
}

int escaladerDemandes(FilePriorite *fp, noeuddemande *listeDemandes, Date aujourdhui)
{
    int nb = 0;
    noeuddemande *aux = listeDemandes;
    while (aux != NULL) {
        Demande *d = aux->demande;
        if (d->statut == EN_ATTENTE
            && comparerDates(aujourdhui, d->echeance) > 0
            && d->priorite != CRITIQUE) {
            retirerDemandeDeLaFile(fp, d->id);
            d->priorite = (Priorite)(d->priorite - 1);
            d->echeance = calculerEcheance(aujourdhui, d->priorite);
            enfilerDemande(fp, d);
            printf("Demande #%d escaladee -> %s (nouvelle echeance %02d/%02d/%d)\n",
                   d->id, prioritetotext(d->priorite),
                   d->echeance.jour, d->echeance.mois, d->echeance.annee);
            nb++;
        }
        aux = aux->suivant;
    }
    return nb;
}

int listerEnRetard(noeuddemande *listeDemandes, Date aujourdhui)
{
    int nb = 0;
    noeuddemande *aux = listeDemandes;
    printf("Demandes en retard au %02d/%02d/%d :\n",
           aujourdhui.jour, aujourdhui.mois, aujourdhui.annee);
    while (aux != NULL) {
        Demande *d = aux->demande;
        if ((d->statut == EN_ATTENTE || d->statut == EN_COURS)
            && comparerDates(aujourdhui, d->echeance) > 0) {
            printf("  #%d  equipement %d  %-8s  %-10s  echeance %02d/%02d/%d  retard %d j\n",
                   d->id, d->idEquipement, prioritetotext(d->priorite), statustotext(d->statut),
                   d->echeance.jour, d->echeance.mois, d->echeance.annee,
                   joursEntre(d->echeance, aujourdhui));
            nb++;
        }
        aux = aux->suivant;
    }
    if (nb == 0)
        printf("  aucune\n");
    return nb;
}
