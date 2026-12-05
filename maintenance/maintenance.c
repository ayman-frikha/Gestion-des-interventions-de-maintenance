#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    if (operations == NULL) return -1.0f;

    long dates[1000];
    int nombre = 0;
    operationnoeud *courant = operations->sommet;

    while (courant != NULL && nombre < 1000) {

        if (courant->data.idEquipement == idEquipement
            && courant->data.code != PREVENTIVE) {
            dates[nombre] = totaljourdate(courant->data.debut);
            nombre++;
        }
        courant = courant->suivant;
    }

    if (nombre < 2)
        return -1.0f;                       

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

float calculerGraviteMoyenne(Pile *operations, noeuddemande *demandes, int idEquipement, CodePanne code){
    if (operations == NULL) return -1.0f;

    int sommeGravite = 0;
    int nombre = 0;
    operationnoeud *courant = operations->sommet;

    while (courant != NULL) {
        if (courant->data.idEquipement == idEquipement && courant->data.code == code) {
            noeuddemande *nd = rechercherDemande(demandes, courant->data.idDemande);
            if (nd != NULL && nd->demande != NULL) {
                sommeGravite += nd->demande->gravite;
                nombre++;
            }
        }
        courant = courant->suivant;
    }

    if (nombre == 0)
        return -1.0f;                       

    return (float)sommeGravite / nombre;
}

int calculerFrequencePredictive(Pile *operations, noeuddemande *demandes, Equipement *eq){
    if (eq == NULL) return -1;

    float mtbf = calculerMTBF(operations, eq->id);
    if (mtbf < 0.0f) {
        return -1;
    }

  
    float kCrit = 1.0f - 0.075f * (eq->criticite - 1);

    int maxRecurrence = 0;
    CodePanne codeDominant = AUTRE;
    for (int c = 0; c <= 4; c++) {
        if (detecterRecurrences(operations, eq->id, (CodePanne)c)) {
            int n = compterPannes(operations, eq->id, (CodePanne)c);
            if (n > maxRecurrence) {
                maxRecurrence = n;
                codeDominant = (CodePanne)c;
            }
        }
    }

    float denominateur = 1.0f;
    if (maxRecurrence >= 2) {
        float graviteMoyenne = calculerGraviteMoyenne(operations, demandes, eq->id, codeDominant);
        if (graviteMoyenne < 0.0f) {
            graviteMoyenne = 1.0f;
        }
        denominateur += 0.20f * (maxRecurrence - 1) + 0.10f * (graviteMoyenne - 1.0f);
    }

    int freq = (int)((mtbf * kCrit) / denominateur);
    if (freq < 1) freq = 1;
    if (freq > 365) freq = 365;
    return freq;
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

            if ((mtbfCourant < 0 && mtbfSuivant >= 0)
                || (mtbfCourant >= 0 && mtbfSuivant >= 0 && mtbfCourant > mtbfSuivant)) {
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
            courant->demande->code == PREVENTIVE &&      
            (courant->demande->statut == EN_ATTENTE || courant->demande->statut == EN_COURS))
            return courant->demande;
        courant = courant->suivant;
    }
    return NULL;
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
            Equipement *eq = rechercherEquipement(parc, courant->idEquipement);
            if (eq != NULL && eq->etat != HORS_SERVICE && chercherDemandePreventive(*demandes, courant->idEquipement) == NULL) {
                
                Demande *d = malloc(sizeof(Demande));
                d->id = genererId(*demandes);
                d->idEquipement = courant->idEquipement;
                strcpy(d->description, "Maintenance preventive");
                d->gravite = 1;
                d->code = PREVENTIVE;                   
                d->priorite = calculerPriorite(eq->criticite, 1);
                d->dateDemande = dateActuelle;
                d->echeance = calculerEcheance(dateActuelle, d->priorite);
                d->nbSignalements = 1;
                d->statut = EN_ATTENTE;
                ajouterDemande(demandes, d);
                enfilerDemande(fp, d);
                nombreGenere++;
            }
            avancerPlan(courant, dateActuelle);
        }
        courant = courant->suivant;
    }
    return nombreGenere;
}

PlanPreventif *ajouterPlan(PlanPreventif *plans, int idEquipement, int frequenceJours, Date debut){
    PlanPreventif *courant = plans;
    while (courant != NULL) {
        if (courant->idEquipement == idEquipement) {
            courant->frequenceJours = frequenceJours;
            avancerPlan(courant, debut);
            return plans;
        }
        courant = courant->suivant;
    }

    PlanPreventif *p = malloc(sizeof(PlanPreventif));
    p->idEquipement = idEquipement;
    p->frequenceJours = frequenceJours;
    avancerPlan(p, debut);
    p->suivant = plans;
    return p;
}

int genererPlansAutoMTBF(PlanPreventif **plans, noeudeq *parc, Pile *operations, noeuddemande *demandes, Date dateActuelle){
    int nombreCree = 0;
    noeudeq *courant = parc;

    while (courant != NULL) {
        bool existe = false;
        PlanPreventif *p = *plans;
        while (p != NULL) {
            if (p->idEquipement == courant->data.id) {
                existe = true;
                break;
            }
            p = p->suivant;
        }

        if (!existe && courant->data.etat != HORS_SERVICE) {
            int freq = calculerFrequencePredictive(operations, demandes, &courant->data);
            if (freq > 0) {
                *plans = ajouterPlan(*plans, courant->data.id, freq, dateActuelle);
                nombreCree++;
            }
        }
        courant = courant->suivant;
    }
    return nombreCree;
}

void libererPlans(PlanPreventif *plans){
    while (plans != NULL) {
        PlanPreventif *suivant = plans->suivant;
        free(plans);
        plans = suivant;
    }
}

void sauvegarderPlans(PlanPreventif *plans) {
    FILE *f = fopen(FICHIER_PLANS, "w");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return;
    }

    PlanPreventif *aux = plans;
    while (aux != NULL) {
        fprintf(f, "%d|%d|%d %d %d|%d %d %d\n",
                aux->idEquipement, aux->frequenceJours,
                aux->derniere.jour, aux->derniere.mois, aux->derniere.annee,
                aux->prochaine.jour, aux->prochaine.mois, aux->prochaine.annee);
        aux = aux->suivant;
    }

    fclose(f);
}

PlanPreventif *chargerPlans(void) {
    FILE *f = fopen(FICHIER_PLANS, "r");
    if (f == NULL) {
        return NULL;
    }

    PlanPreventif *tete = NULL;
    PlanPreventif *queue = NULL;
    PlanPreventif p;

    while (fscanf(f, "%d|%d|%d %d %d|%d %d %d\n",
                  &p.idEquipement, &p.frequenceJours,
                  &p.derniere.jour, &p.derniere.mois, &p.derniere.annee,
                  &p.prochaine.jour, &p.prochaine.mois, &p.prochaine.annee) == 8) {
        PlanPreventif *nouveau = malloc(sizeof(PlanPreventif));
        *nouveau = p;
        nouveau->suivant = NULL;
        if (tete == NULL) {
            tete = nouveau;
        } else {
            queue->suivant = nouveau;
        }
        queue = nouveau;
    }

    fclose(f);
    return tete;
}

void afficherPlans(PlanPreventif *plans, Date aujourdhui) {
    if (plans == NULL) {
        printf("Aucun plan preventif.\n");
        return;
    }
    PlanPreventif *aux = plans;
    while (aux != NULL) {
        printf("Equipement #%d | tous les %d j | derniere %02d/%02d/%04d | prochaine %02d/%02d/%04d",
               aux->idEquipement, aux->frequenceJours,
               aux->derniere.jour, aux->derniere.mois, aux->derniere.annee,
               aux->prochaine.jour, aux->prochaine.mois, aux->prochaine.annee);
        if (totaljourdate(aux->prochaine) <= totaljourdate(aujourdhui)) {
            printf("  [ECHU]");
        }
        printf("\n");
        aux = aux->suivant;
    }
}
