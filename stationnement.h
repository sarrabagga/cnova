/* stationnement.h - Un séjour d'un véhicule dans le parking */
#ifndef STATIONNEMENT_H
#define STATIONNEMENT_H
#include "config.h"
#include "datetime.h"

typedef struct {
    char      matricule[LONG_MATRICULE];
    int       numero_place;
    DateHeure entree;
    DateHeure sortie;
    long      duree_attente;     /* minutes passées dans la file avant d'entrer */
    double    montant;           /* facturé à la sortie (Module C) */
} Stationnement;

/* Stationnement actuellement en cours sur une place (indexé par place) */
typedef struct {
    Stationnement sta;
    int actif;
} StationnementEnCours;

void stationnement_init(Stationnement *s, const char *matricule, int place,
                        DateHeure entree, long attente);
long stationnement_duree(const Stationnement *s);
void stationnement_afficher_entete(void);
void stationnement_afficher(const Stationnement *s);

#endif