#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include"historique-stat.h"
#include "../techniciens/techniciens.h"
#include "../types.h"
#include "../equipment/equipements.h"
#include "../demande/demande.h"
#include "../file des intervention/intervention.h"

void afficherHistoriqueOperation(Pile* p) {
    if (p == NULL || p->sommet == NULL) {
        printf("Aucune intervention dans l'historique.\n");
        return;
    }

    operationnoeud* aux = p->sommet;
    int compteur = 0;

    while (aux != NULL) {
        if (aux->data.fin.annee != 0) {
            AfficherDetailOperation(&aux->data);
            compteur++;
        }
        aux = aux->suivant;
    }

    if (compteur == 0) {
        printf("Aucune intervention cloturee dans l'historique.\n");
    }
}

void historiqueEquipement(Pile* pileOp, noeudeq* parc, int idEquipement) {
    Equipement* eq = rechercherEquipement(parc, idEquipement);
    if (eq == NULL) {
        printf("Erreur : equipement #%d introuvable.\n", idEquipement);
        return;
    }

    printf("\n=== HISTORIQUE EQUIPEMENT #%d (%s) | Etat actuel : %s | Pannes cumulees : %d ===\n",
           eq->id, eq->nom, etateq(eq->etat), eq->nbPannes);

    if (pileOp == NULL || pileOp->sommet == NULL) {
        printf("Aucune intervention enregistree sur cet equipement.\n");
        return;
    }

    operationnoeud* aux = pileOp->sommet;
    int nbCloturees = 0;
    int nbEnCours = 0;
    float coutEquip = 0.0;
    float dureeEquip = 0.0;

    while (aux != NULL) {
        if (aux->data.idEquipement == idEquipement) {
            AfficherDetailOperation(&aux->data);
            if (aux->data.fin.annee != 0) {
                nbCloturees++;
                coutEquip += aux->data.cout;
                dureeEquip += aux->data.duree;
            } else {
                nbEnCours++;
            }
        }
        aux = aux->suivant;
    }

    if (nbCloturees == 0 && nbEnCours == 0) {
        printf("Aucune intervention enregistree sur cet equipement.\n");
    } else {
        printf("Bilan Equipement #%d : %d cloturee(s), %d en cours | Duree cumulee : %.1fh | Cout total : %.2f DT\n",
                idEquipement, nbCloturees, nbEnCours, dureeEquip, coutEquip);
    }
}

void interventionsParPriorite(Pile* pileOp, noeuddemande* listeDemandes) {
    int comptes[4] = {0, 0, 0, 0};
    int total = 0;

    if (pileOp != NULL) {
        operationnoeud *aux = pileOp->sommet;
        while (aux != NULL) {
            noeuddemande *nd = rechercherDemande(listeDemandes, aux->data.idDemande);
            if (nd != NULL) {
                comptes[nd->demande->priorite]++;
                total++;
            }
            aux = aux->suivant;
        }
    }

    printf("\n=== INTERVENTIONS PAR PRIORITE (Total : %d) ===\n", total);
    for (int i = 0; i < 4; i++) {
        printf("  - %s : %d\n", prioritetotext((Priorite)i), comptes[i]);
    }
}

float dureeMoyenneInterventions(Pile *pileOp) {
    if (pileOp == NULL || pileOp->sommet == NULL) {
        return 0.0;
    }

    operationnoeud *aux = pileOp->sommet;
    float sommeDuree = 0.0;
    int nbTerminees = 0;

    while (aux != NULL) {
        if (aux->data.fin.annee != 0) {
            sommeDuree += aux->data.duree;
            nbTerminees++;
        }
        aux = aux->suivant;
    }

    if (nbTerminees == 0) {
        return 0.0f;
    }
    return sommeDuree / nbTerminees;
}

float coutTotalInterventions(Pile *pileOp) {
    if (pileOp == NULL || pileOp->sommet == NULL) {
        return 0.0f;
    }

    operationnoeud *aux = pileOp->sommet;
    float total = 0.0f;

    while (aux != NULL) {
        if (aux->data.fin.annee != 0) {
            total += aux->data.cout;
        }
        aux = aux->suivant;
    }
    return total;
}
Equipement* equipementPlusEnPanne(noeudeq* parc) {
    if (parc == NULL) {
        return NULL;
    }

    noeudeq* aux = parc;
    Equipement* h = &aux->data;

    while (aux != NULL) {
        if (aux->data.nbPannes > h->nbPannes) {
            h = &aux->data;
        }
        aux = aux->suivant;
    }
    return h;
}

float tauxDisponibiliteParc(noeudeq *parc) {
    if (parc == NULL) {
        return 0.0f;
    }

    noeudeq *aux = parc;
    int total = 0;
    int enService = 0;

    while (aux != NULL) {
        total++;
        if (aux->data.etat == EN_SERVICE) {
            enService++;
        }
        aux = aux->suivant;
    }

    if (total == 0) {
        return 0.0f;
    }
    return ((float)enService / total) * 100.0f;
}
//arbre
void calculerBilanEquipement(Pile* pileOp, int idEq, float* coutOut, int* nbOut) {
    *coutOut = 0.0f;
    *nbOut = 0;
    if (pileOp == NULL) return;

    operationnoeud *aux = pileOp->sommet;
    while (aux != NULL) {
        if (aux->data.idEquipement == idEq && aux->data.fin.annee != 0) {
            *coutOut += aux->data.cout;
            (*nbOut)++;
        }
        aux = aux->suivant;
    }
}

NoeudStatArbre* insererStatArbre(NoeudStatArbre *racine, Equipement *eq, float cout, int nbOp) {
    if (racine == NULL) {
        NoeudStatArbre *nouveau = (NoeudStatArbre*)malloc(sizeof(NoeudStatArbre));
        if (nouveau == NULL){
        return NULL;
        }
        nouveau->eq = eq;
        nouveau->coutTotal = cout;
        nouveau->nbInterventions = nbOp;
        nouveau->gauche = NULL;
        nouveau->droite = NULL;
        return nouveau;
    }
    if (cout < racine->coutTotal) {
        racine->gauche = insererStatArbre(racine->gauche, eq, cout, nbOp);
    } else {
        racine->droite = insererStatArbre(racine->droite, eq, cout, nbOp);
    }
    return racine;
}
void afficherClassementDecroissant(NoeudStatArbre *racine, int* rang) {
    if (racine != NULL) {
        afficherClassementDecroissant(racine->droite, rang);
        printf("  #%d | ID %d | %s | Pannes : %d | Ops : %d | Cout : %.3f DT\n",
               (*rang)++, racine->eq->id, racine->eq->nom,
               racine->eq->nbPannes, racine->nbInterventions, racine->coutTotal);
        afficherClassementDecroissant(racine->gauche, rang);
    }
}
void libererStatArbre(NoeudStatArbre *racine) {
    if (racine != NULL) {
        libererStatArbre(racine->gauche);
        libererStatArbre(racine->droite);
        free(racine);
    }
}
void classementEquipementsParCout(noeudeq *parc, Pile *pileOp) {
    if (parc == NULL) {
        printf("Aucun equipement dans le parc.\n");
        return;
    }

    NoeudStatArbre *racine = NULL;
    noeudeq *aux = parc;

    while (aux != NULL) {
        float cout = 0.0f;
        int nbOp = 0;
        calculerBilanEquipement(pileOp, aux->data.id, &cout, &nbOp);
        racine = insererStatArbre(racine, &aux->data, cout, nbOp);
        aux = aux->suivant;
    }
    printf("\n=== CLASSEMENT DES EQUIPEMENTS PAR COUT DE MAINTENANCE ===\n");
    int rang = 1;
    afficherClassementDecroissant(racine,&rang);

    libererStatArbre(racine);
}
void afficherTableauDeBord(Pile *pileOp, noeudeq *parc, noeuddemande *listeDemandes) {
    printf("\n============================================================\n");
    printf("              TABLEAU DE BORD & STATISTIQUES\n");
    printf("============================================================\n");
    printf("Duree moyenne des interventions : %.2f h\n", dureeMoyenneInterventions(pileOp));
    printf("Cout total de maintenance       : %.3f DT\n", coutTotalInterventions(pileOp));
    printf("Taux de disponibilite du parc   : %.1f %%\n", tauxDisponibiliteParc(parc));

    Equipement *pep = equipementPlusEnPanne(parc);
    if (pep != NULL && pep->nbPannes > 0) {
        printf("Equipement le plus en panne     : #%d %s (%d panne(s))\n",
               pep->id, pep->nom, pep->nbPannes);
    } else {
        printf("Equipement le plus en panne     : Aucune panne enregistree\n");
    }

    interventionsParPriorite(pileOp, listeDemandes);
    printf("============================================================\n");
}