/* vehicule.h - Véhicule, validation et comparaison des matricules */
#ifndef VEHICULE_H
#define VEHICULE_H
#include <stddef.h>
#include "config.h"

typedef enum { VOITURE, MOTO, CAMION } TypeVehicule;
#define NB_TYPES_VEHICULE 3

typedef enum { EN_PARKING, EN_ATTENTE, HORS_PARKING } EtatVehicule;

typedef struct {
    char         matricule[LONG_MATRICULE];      /* "NNN TUN NNNN" */
    TypeVehicule type;
    int          electrique;                     /* 1 = véhicule électrique */
    int          handicape;                      /* 1 = personne à mobilité réduite */
    char         proprietaire[LONG_PROPRIETAIRE];
    EtatVehicule etat;
} Vehicule;

int  extraire_matricule(const char *m, int *gauche, int *droite);
int  valider_matricule(const char *m);
int  normaliser_matricule(const char *in, char *out, size_t taille);
int  comparer_matricule(const char *a, const char *b);
int  creer_vehicule(Vehicule *v, const char *matricule, TypeVehicule type,
                    int electrique, int handicape, const char *proprietaire);

const char *type_vehicule_chaine(TypeVehicule t);
const char *etat_vehicule_chaine(EtatVehicule e);
void vehicule_afficher_entete(void);
void vehicule_afficher(const Vehicule *v);

#endif