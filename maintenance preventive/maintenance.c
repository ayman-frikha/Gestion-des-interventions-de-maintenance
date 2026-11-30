#include <stdio.h>
#include <stdlib.h>
#include "maintenance.h"

static long dateEnJours(Date date)
{
    long jours = date.annee * 365L + date.annee / 4
               - date.annee / 100 + date.annee / 400;
    jours += date.mois * 30L + date.jour;
    return jours;
}

int compterPannes(Operation *operations, int idEquipement, CodePanne code)
{
    int nombre = 0;
    Operation *courant = operations;

    while (courant != NULL) {
        if (courant->idEquipement == idEquipement && courant->code == code)
            nombre++;
        courant = courant->suivant;
    }
    return nombre;
}

bool detecterRecurrences(Operation *operations, int idEquipement, CodePanne code)
{
    return compterPannes(operations, idEquipement, code) >= 2;
}

float calculerMTBF(Operation *operations, int idEquipement)
{
    long dates[1000];
    int nombre = 0;
    Operation *courant = operations;

    while (courant != NULL && nombre < 1000) {
        if (courant->idEquipement == idEquipement) {
            dates[nombre] = dateEnJours(courant->debut);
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

noeudeq *trierParMTBF(noeudeq *equipements, Operation *operations)
{
    bool modification;

    if (equipements == NULL)
        return NULL;

    do {
        modification = false;
        noeudeq *courant = equipements;

        while (courant != NULL && courant->suivant != NULL) {
            float mtbfCourant =
                calculerMTBF(operations, courant->data.id);
            float mtbfSuivant =
                calculerMTBF(operations, courant->suivant->data.id);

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

int verifierPlans(PlanPreventif *plans, Date dateActuelle)
{
    int nombreEchus = 0;
    PlanPreventif *courant = plans;

    while (courant != NULL) {
        if (dateEnJours(courant->prochaine) <= dateEnJours(dateActuelle))
            nombreEchus++;
        courant = courant->suivant;
    }
    return nombreEchus;
}

static Demande *chercherDemandePreventive(Demande *demandes, int idEquipement)
{
    Demande *courant = demandes;

    while (courant != NULL) {
        if (courant->idEquipement == idEquipement &&
            courant->code == AUTRE &&
            (courant->statut == EN_ATTENTE || courant->statut == EN_COURS))
            return courant;
        courant = courant->suivant;
    }
    return NULL;
}

static int nouvelIdDemande(Demande *demandes)
{
    int maximum = 0;
    while (demandes != NULL) {
        if (demandes->id > maximum)
            maximum = demandes->id;
        demandes = demandes->suivant;
    }
    return maximum + 1;
}

static void avancerPlan(PlanPreventif *plan, Date dateActuelle)
{
    plan->derniere = dateActuelle;

    int nombreJours = plan->frequenceJours;

    plan->prochaine.annee = dateActuelle.annee;
    plan->prochaine.mois = dateActuelle.mois;
    plan->prochaine.jour = dateActuelle.jour;

    while (nombreJours > 0) {
        plan->prochaine.jour++;
        nombreJours--;
        if (plan->prochaine.jour > 30) {
            plan->prochaine.jour = 1;
            plan->prochaine.mois++;
            if (plan->prochaine.mois > 12) {
                plan->prochaine.mois = 1;
                plan->prochaine.annee++;
            }
        }
    }
}

int genererPreventives(PlanPreventif *plans, Demande **demandes, Date dateActuelle)
{
    int nombreGenere = 0;
    PlanPreventif *courant = plans;

    while (courant != NULL) {
        if (dateEnJours(courant->prochaine) <= dateEnJours(dateActuelle)) {
            if (chercherDemandePreventive(*demandes, courant->idEquipement) == NULL) {
                Demande *nouvelle = (Demande *)calloc(1, sizeof(Demande));
                if (nouvelle != NULL) {
                    nouvelle->id = nouvelIdDemande(*demandes);
                    nouvelle->idEquipement = courant->idEquipement;
                    snprintf(nouvelle->description,
                             sizeof(nouvelle->description),
                             "Maintenance preventive");
                    nouvelle->gravite = 1;
                    nouvelle->code = AUTRE;
                    nouvelle->priorite = BASSE;
                    nouvelle->dateDemande = dateActuelle;
                    nouvelle->echeance = dateActuelle;
                    nouvelle->nbSignalements = 0;
                    nouvelle->statut = EN_ATTENTE;
                    nouvelle->suivant = *demandes;
                    *demandes = nouvelle;
                    nombreGenere++;
                }
            }
            avancerPlan(courant, dateActuelle);
        }
        courant = courant->suivant;
    }
    return nombreGenere;
}
