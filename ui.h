/* ui.h - Interface console : saisies sécurisées et actions du menu */
#ifndef UI_H
#define UI_H
#include <stddef.h>
#include "parking.h"

/* ---- Saisies sécurisées (jamais de scanf nu : tout passe par fgets) ---- */
void ui_activer_echo(void);                       /* recopie les saisies (tests redirigés) */
void lire_ligne(const char *invite, char *buf, size_t taille);
int  lire_entier(const char *invite, int min, int max);
int  lire_oui_non(const char *invite);
int  ui_saisir_vehicule(Vehicule *v);             /* 1 = OK, 0 = annulé */

/* ---- Actions du menu administrateur ---- */
void ui_entree(Parking *p);
void ui_sortie(Parking *p);
void ui_places(const Parking *p);
void ui_files(const Parking *p);
void ui_liste_vehicules(const Parking *p);
void ui_recherche_vehicule(Parking *p);
void ui_statistiques(const Parking *p);
void ui_historique(const Parking *p);
void ui_historique_vehicule(const Parking *p);
void ui_annuler_attente(Parking *p);
void ui_supprimer_registre(Parking *p);
void ui_avancer_horloge(void);

#endif