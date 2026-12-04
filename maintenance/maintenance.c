#include <stdio.h>
#include <stdlib.h>
#include "maintenance.h"
#include "../demande/demande.h"
#include "../escalade/escalade.h"
#include "../equipment/equipements.h"
#include "../file des intervention/intervention.h"
#include "../techniciens/techniciens.h"

int compterPannes(Pile *operations, int idEquipement, CodePanne code){
    int nombre = 0;
    if (operations == NULL) return 0;

    operationnoeud *courant = operations->sommet;
    while (courant != NULL) {
        if (courant->data.idEquipement == idEquipement && courant->data.code == code)
            nombre++;
        courant = courant->suivant;
    }
    return nombre;
}

bool detecterRecurrences(Pile *operations, int idEquipement, CodePanne code){
    return compterPannes(operations, idEquipement, code) >= 2;
}

float calculerMTBF(Pile *operations, int idEquipement){
    if (operations == NULL) return 0.0f;

    long dates[1000];
    int nombre = 0;
    operationnoeud *courant = operations->sommet;

    while (courant != NULL && nombre < 1000) {
        if (courant->data.idEquipement == idEquipement) {
            dates[nombre] = totaljourdate(courant->data.debut);
            nombre++;
        }
        courant = courant->suivant;
    }

    if (nombre < 2)
        return 0.0f;

    for (int i = 0; i < nombre - 1; i++) {
        for (int j = i + 1; j < nombre; j++) {
            if (dates[j] < dates[i]) {
                long temporaire = dates[i];
                dates[i] = dates[j];
                dates[j] = temporaire;
            }
        }
    }

    long ecartTotal = 0;
    for (int i = 1; i < nombre; i++)
        ecartTotal += dates[i] - dates[i - 1];

    return (float)ecartTotal / (nombre - 1);
}

noeudeq *trierParMTBF(noeudeq *equipements, Pile *operations){
    bool modification;

    if (equipements == NULL)
        return NULL;

    do {
        modification = false;
        noeudeq *courant = equipements;

        while (courant != NULL && courant->suivant != NULL) {
            float mtbfCourant = calculerMTBF(operations, courant->data.id);
            float mtbfSuivant = calculerMTBF(operations, courant->suivant->data.id);

            if (mtbfCourant > mtbfSuivant) {
                Equipement temporaire = courant->data;
                courant->data = courant->suivant->data;
                courant->suivant->data = temporaire;
                modification = true;
            }
            courant = courant->suivant;
        }
    } while (modification);

    return equipements;
}

int verifierPlans(PlanPreventif *plans, Date dateActuelle){
    int nombreEchus = 0;
    PlanPreventif *courant = plans;

    while (courant != NULL) {
        if (totaljourdate(courant->prochaine) <= totaljourdate(dateActuelle))
            nombreEchus++;
        courant = courant->suivant;
    }
    return nombreEchus;
}

Demande *chercherDemandePreventive(noeuddemande *demandes, int idEquipement){
    noeuddemande *courant = demandes;

    while (courant != NULL) {
        if (courant->demande != NULL &&
            courant->demande->idEquipement == idEquipement &&
            courant->demande->code == AUTRE &&
            (courant->demande->statut == EN_ATTENTE || courant->demande->statut == EN_COURS))
            return courant->demande;
        courant = courant->suivant;
    }
    return NULL;
}

int nouvelIdDemande(noeuddemande *listeDemandes){
    int maximum = 0;
    while (listeDemandes != NULL) {
        if (listeDemandes->demande != NULL && listeDemandes->demande->id > maximum) {
            maximum = listeDemandes->demande->id;
        }
        listeDemandes = listeDemandes->suivant;
    }
    return maximum + 1;
}

void avancerPlan(PlanPreventif *plan, Date dateActuelle){
    plan->derniere = dateActuelle;
    plan->prochaine = dateActuelle;

    for (int i = 0; i < plan->frequenceJours; i++) {
        plan->prochaine = lendemain(plan->prochaine); 
    }
}

int genererPreventives(PlanPreventif *plans, noeudeq *parc, noeuddemande **demandes, FilePriorite *fp, Date dateActuelle){
    int nombreGenere = 0;
    PlanPreventif *courant = plans;

    while (courant != NULL) {
        if (totaljourdate(courant->prochaine) <= totaljourdate(dateActuelle)) {
            if (chercherDemandePreventive(*demandes, courant->idEquipement) == NULL) {
                Demande *nouvelle = creerDemande(parc,demandes,fp,courant->idEquipement,AUTRE,1,"Maintenance preventive",dateActuelle );
                if (nouvelle != NULL) {
                    nombreGenere++;
                }
            }
            avancerPlan(courant, dateActuelle);
        }
        courant = courant->suivant;
    }
    return nombreGenere;
}
