
#ifndef ABR_H
#define ABR_H
#include "vehicule.h"

typedef struct NoeudABR {
    Vehicule v;
    struct NoeudABR *gauche, *droit;
} NoeudABR;

NoeudABR *abr_inserer(NoeudABR *racine, Vehicule v, int *ok);
Vehicule *abr_rechercher(NoeudABR *racine, const char *matricule);
NoeudABR *abr_supprimer(NoeudABR *racine, const char *matricule, int *ok);
void      abr_afficher_infixe(const NoeudABR *racine);
void      abr_parcourir(const NoeudABR *racine,
                        void (*f)(const Vehicule *, void *), void *ctx);
int       abr_compter(const NoeudABR *racine);
void      abr_liberer(NoeudABR *racine);

#endif