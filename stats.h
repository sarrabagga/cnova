/* stats.h - Statistiques du parking */
#ifndef STATS_H
#define STATS_H
#include "parking.h"

typedef struct {
    int    total[NB_TYPES_PLACE], occupees[NB_TYPES_PLACE], en_file[NB_TYPES_PLACE];
    double taux_global, taux_type[NB_TYPES_PLACE];
    int    presents[NB_TYPES_VEHICULE], attente[NB_TYPES_VEHICULE];
    int    presents_elec, presents_handi, attente_elec, attente_handi;
    int    nb_stationnements;
    double duree_moyenne;               /* minutes */
    double attente_moyenne;             /* minutes, sur tous les stationnements */
    double attente_moyenne_attendus;    /* minutes, sur ceux qui ont attendu    */
    double chiffre_affaires;
    int    place_max, utilisations_max; /* place_max = 0 si aucune utilisation  */
} Stats;

void stats_calculer(const Parking *p, Stats *s);
void stats_afficher(const Parking *p);

#endif