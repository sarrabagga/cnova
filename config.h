#ifndef CONFIG_H
#define CONFIG_H

#ifndef MAX_PLACES
#define MAX_PLACES            50
#endif
#ifndef NB_PLACES_HANDICAPE
#define NB_PLACES_HANDICAPE    5   
#endif
#ifndef NB_PLACES_ELECTRIQUE
#define NB_PLACES_ELECTRIQUE   5   
#endif
#define NB_PLACES_NORMALE (MAX_PLACES - NB_PLACES_HANDICAPE - NB_PLACES_ELECTRIQUE)

#if NB_PLACES_NORMALE < 0
#error "NB_PLACES_HANDICAPE + NB_PLACES_ELECTRIQUE depasse MAX_PLACES"
#endif

#define LONG_MATRICULE     16
#define LONG_PROPRIETAIRE  50


#ifndef FICHIER_HISTORIQUE
#define FICHIER_HISTORIQUE "data/historique.dat"
#endif

#define TARIF_MOTO      1.0
#define TARIF_VOITURE   2.0
#define TARIF_CAMION    4.0
#define COEF_HANDICAPE  0.5   
#define COEF_ELECTRIQUE 1.5   

/* 0 : un véhicule handicapé n'utilise QUE les places handicapées (strict).
 * 1 : s'il n'y en a plus, il peut prendre une place normale ; la file
 *     handicapés passe alors avant la file normale pour ces places.      */
#ifndef HANDICAPE_PEUT_UTILISER_NORMALE
#define HANDICAPE_PEUT_UTILISER_NORMALE 0
#endif

#endif