#ifndef TYPES_H
#define TYPES_H
typedef struct { int jour, mois, annee; } Date;
typedef enum { EN_SERVICE, EN_PANNE, EN_MAINTENANCE, HORS_SERVICE } EtatEquipement;
typedef enum { CRITIQUE = 0, HAUTE = 1, MOYENNE = 2, BASSE = 3 } Priorite;
typedef enum { EN_ATTENTE, EN_COURS, TERMINEE, ANNULEE } StatutDemande;
typedef enum { ELECTRIQUE, MECANIQUE, HYDRAULIQUE, LOGICIEL, AUTRE, PREVENTIVE} CodePanne;
typedef struct Equipement {
    int id;
    char nom[50], type[30], localisation[50];
    int criticite;                       
    EtatEquipement etat;
    Date miseEnService, derniereIntervention;
    int nbPannes;
} Equipement;
typedef struct noeudequipement{
    Equipement data;
    struct noeudequipement *suivant;
}noeudeq;
typedef struct Technicien {
    int id;
    char nom[50];
    CodePanne specialite;
    int charge;
    int chargeMax;
    int disponible;
} Technicien;
typedef struct noeudtechnicien{
    Technicien info;
    struct noeudtechnicien *suivant;
}noeudtech;
typedef struct Demande {
    int id, idEquipement;
    char description[200];
    int gravite;                          
    CodePanne code;
    Priorite priorite;                     
    Date dateDemande, echeance;            
    int nbSignalements;                    
    StatutDemande statut;
} Demande;
typedef struct noeuddemande {
    Demande *demande;
    struct noeuddemande *suivant;
} noeuddemande;

typedef struct { noeuddemande *tete, *queue; int taille; } File; 
typedef struct { File niveaux[4]; } FilePriorite;

typedef struct Operation {
    int id, idDemande, idEquipement, idTechnicien;
    Date debut, fin;
    float duree, cout;
    CodePanne code;
    char rapport[200];
} Operation;
typedef struct operationnoeud{
    Operation data;
    struct operationnoeud* suivant;
}operationnoeud;

typedef struct {operationnoeud *sommet; int taille; } Pile;
typedef struct PlanPreventif {                                    
    int idEquipement, frequenceJours;
    Date derniere, prochaine;
    struct PlanPreventif *suivant;
} PlanPreventif;
typedef struct NoeudStatArbre {
    Equipement *eq;
    float coutTotal;
    int nbInterventions;
    struct NoeudStatArbre *gauche;
    struct NoeudStatArbre *droite;
} NoeudStatArbre;

#endif
