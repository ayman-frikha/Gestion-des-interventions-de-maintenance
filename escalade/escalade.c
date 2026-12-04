#include <stdio.h>
#include "escalade.h"
#include <stdlib.h>
#include "../demande/demande.h"
#include "../file des intervention/intervention.h"
#include "../equipment/equipements.h"

static const int jours[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
static const int delais[4] = {1, 3, 7, 14};
int estbissextile(int a){
    return a%4==0 ; 
}
long totaljourdate(Date d){
    long total = (d.annee - 1) * 365L + (d.annee - 1) / 4;   
    for (int i = 0; i < d.mois - 1; i++)                    
        total += jours[i];
    if (d.mois > 2 && estbissextile(d.annee))                
        total += 1;
    return total + d.jour;                                   
}

int joursentre(Date d1, Date d2){
    return (totaljourdate(d2) - totaljourdate(d1));
}
int joursdansmois(int mois, int annee){
    if (mois == 2 && estbissextile(annee))
        return 29;
    return jours[mois - 1];
}
Date lendemain(Date d){
    d.jour++;
    if (d.jour > joursdansmois(d.mois, d.annee)) {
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

int escaladerDemandes(FilePriorite *fp, noeuddemande *listeDemandes, Date today)
{
    int nb = 0;
    noeuddemande *aux = listeDemandes;
    while (aux != NULL) {
        Demande *d = aux->demande;
        if (d->statut == EN_ATTENTE
            && comparerDates(today, d->echeance) > 0
            && d->priorite != CRITIQUE) {
            retirerDemandeDeLaFile(fp, d->id);
            d->priorite = (Priorite)(d->priorite - 1);
            d->echeance = calculerEcheance(today, d->priorite);
            enfilerDemande(fp, d);
            printf("Demande #%d escaladee -> %s (nouvelle echeance %d/%d/%d)\n",
                   d->id, prioritetotext(d->priorite),
                   d->echeance.jour, d->echeance.mois, d->echeance.annee);
            nb++;
        }
        aux = aux->suivant;
    }
    return nb;
}

int listerEnRetard(noeuddemande *listeDemandes, Date tod)
{
    int nb = 0;
    noeuddemande *aux = listeDemandes;
    printf("Demandes en retard au %d/%d/%d :\n",
           tod.jour, tod.mois, tod.annee);
    while (aux != NULL) {
        Demande *d = aux->demande;
        if ((d->statut == EN_ATTENTE || d->statut == EN_COURS)
            && comparerDates(tod, d->echeance) > 0) {
            printf("  #%d  equipement %d  %s  %s  echeance %d/%d/%d  retard %d j\n",
                   d->id, d->idEquipement, prioritetotext(d->priorite), statustotext(d->statut),
                   d->echeance.jour, d->echeance.mois, d->echeance.annee,
                   joursentre(d->echeance, tod));
            nb++;
        }
        aux = aux->suivant;
    }
    if (nb == 0)
        printf("aucune\n");
    return nb;
}
