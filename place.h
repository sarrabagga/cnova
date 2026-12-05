/* place.h - Places du parking (tableau de taille fixe MAX_PLACES) */
#ifndef PLACE_H
#define PLACE_H
#include "config.h"
#include "vehicule.h"

typedef enum { DISPONIBLE, OCCUPEE } EtatPlace;
typedef enum { NORMALE, HANDICAPE, ELECTRIQUE } TypePlace;
#define NB_TYPES_PLACE 3

typedef struct {
    int       numero;                       /* 1..MAX_PLACES */
    EtatPlace etat;
    TypePlace type;
    char      matricule[LONG_MATRICULE];    /* "" si disponible */
    int       nb_utilisations;              /* pour "place la plus utilisée" */
} Place;

void        places_init(Place t[]);
int         place_affecter(Place t[], int numero, const char *matricule);
int         place_liberer(Place t[], int numero);
int         place_chercher_vehicule(const Place t[], const char *matricule);
int         places_compter_total(const Place t[], TypePlace type);
int         places_compter_occupees(const Place t[], TypePlace type);
TypePlace   type_place_requis(const Vehicule *v);
const char *type_place_chaine(TypePlace t);
void        places_afficher(const Place t[]);

#endif