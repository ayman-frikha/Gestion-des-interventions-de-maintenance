#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include"historique-stat.h"
#include "../techniciens/techniciens.h"
#include "../types.h"

void afficherHistoriqueOperation(Pile *p) {
    if (p == NULL || p->sommet == NULL) {
        printf("Aucune intervention dans l'historique.\n");
        return;
    }

    operationnoeud *aux = p->sommet;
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


