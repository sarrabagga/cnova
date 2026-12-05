/* parking.h - Coeur de l'application : entrées, sorties, files, promotion */
#ifndef PARKING_H
#define PARKING_H
#include "config.h"
#include "datetime.h"
#include "vehicule.h"
#include "abr.h"
#include "place.h"
#include "pile.h"
#include "file.h"
#include "stationnement.h"
#include "tarif.h"
#include "historique.h"

typedef struct {
    NoeudABR            *abr;                          /* registre des véhicules   */
    Place                places[MAX_PLACES];           /* tableau des places       */
    Pile                 piles[NB_TYPES_PLACE];        /* places libres par type   */
    File                 files[NB_TYPES_PLACE];        /* files d'attente par type */
    StationnementEnCours en_cours[MAX_PLACES];
    Historique           histo;
} Parking;

typedef enum { ENTREE_OK, ENTREE_ATTENTE, ENTREE_ERR_FORMAT,
               ENTREE_ERR_DOUBLON, ENTREE_ERR_MEMOIRE } ResultatEntree;

typedef enum { SORTIE_OK, SORTIE_ERR_FORMAT, SORTIE_ERR_INCONNU,
               SORTIE_ERR_NON_PRESENT } ResultatSortie;

typedef struct {
    Vehicule      vehicule;          /* copie du véhicule sorti */
    Stationnement sta;
    double        montant;
    int           historique_ok;     /* 1 si écrit dans le fichier */
    /* véhicule de la file entré automatiquement grâce à la place libérée */
    int           promu;
    char          matricule_promu[LONG_MATRICULE];
    int           place_promue;
    long          attente_promue;
} SortieInfo;

/* Retourne le nombre de lignes d'historique chargées (>= 0) */
int            parking_init(Parking *p);
void           parking_liberer(Parking *p);

/* *info = n° de place (ENTREE_OK) ou position dans la file (ENTREE_ATTENTE) */
ResultatEntree entrer_vehicule(Parking *p, const Vehicule *saisi, int *info);
ResultatSortie sortir_vehicule(Parking *p, const char *matricule, SortieInfo *info);
ResultatSortie parking_annuler_attente(Parking *p, const char *matricule);
int            parking_supprimer_registre(Parking *p, const char *matricule);

void           parking_afficher_files(const Parking *p);
const char    *message_entree(ResultatEntree r);
const char    *message_sortie(ResultatSortie r);

#endif