#include "escalade.h"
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