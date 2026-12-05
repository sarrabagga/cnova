#ifndef HISTORIQUE_H
#define HISTORIQUE_H
#include "stationnement.h"

typedef struct {
    Stationnement *tab;      
    int nb, capacite;
} Historique;

void historique_init(Historique *h);
int  historique_charger(Historique *h);                     
int  historique_ajouter(Historique *h, const Stationnement *s); 
void historique_afficher(const Historique *h);
int  historique_rechercher(const Historique *h, const char *matricule); 
void historique_liberer(Historique *h);

#endif