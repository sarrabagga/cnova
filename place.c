/* place.c
 * Choix du tableau fixe : l'accès par numéro est en O(1) (place n° k = case k-1)
 * et la capacité ne peut jamais dépasser MAX_PLACES.
 * Disposition : places 1..H handicapées, puis E électriques, puis les normales. */
#include <stdio.h>
#include <string.h>
#include "place.h"

void places_init(Place t[])
{
    for (int i = 0; i < MAX_PLACES; i++) {
        t[i].numero = i + 1;
        t[i].etat = DISPONIBLE;
        t[i].matricule[0] = '\0';
        t[i].nb_utilisations = 0;
        if (i < NB_PLACES_HANDICAPE)                         t[i].type = HANDICAPE;
        else if (i < NB_PLACES_HANDICAPE + NB_PLACES_ELECTRIQUE) t[i].type = ELECTRIQUE;
        else                                                 t[i].type = NORMALE;
    }
}

int place_affecter(Place t[], int numero, const char *matricule)
{
    if (numero < 1 || numero > MAX_PLACES) return 0;
    Place *p = &t[numero - 1];
    if (p->etat != DISPONIBLE) return 0;
    p->etat = OCCUPEE;
    strncpy(p->matricule, matricule, sizeof p->matricule - 1);
    p->matricule[sizeof p->matricule - 1] = '\0';
    p->nb_utilisations++;
    return 1;
}

int place_liberer(Place t[], int numero)
{
    if (numero < 1 || numero > MAX_PLACES) return 0;
    Place *p = &t[numero - 1];
    if (p->etat != OCCUPEE) return 0;
    p->etat = DISPONIBLE;
    p->matricule[0] = '\0';
    return 1;
}

int place_chercher_vehicule(const Place t[], const char *matricule)
{
    for (int i = 0; i < MAX_PLACES; i++)
        if (t[i].etat == OCCUPEE && strcmp(t[i].matricule, matricule) == 0)
            return t[i].numero;
    return 0;
}

int places_compter_total(const Place t[], TypePlace type)
{
    int n = 0;
    for (int i = 0; i < MAX_PLACES; i++) if (t[i].type == type) n++;
    return n;
}

int places_compter_occupees(const Place t[], TypePlace type)
{
    int n = 0;
    for (int i = 0; i < MAX_PLACES; i++)
        if (t[i].type == type && t[i].etat == OCCUPEE) n++;
    return n;
}

/* Place spéciale requise : handicapé prioritaire sur électrique */
TypePlace type_place_requis(const Vehicule *v)
{
    if (v->handicape)  return HANDICAPE;
    if (v->electrique) return ELECTRIQUE;
    return NORMALE;
}

const char *type_place_chaine(TypePlace t)
{
    switch (t) {
        case NORMALE:    return "NORMALE";
        case HANDICAPE:  return "HANDICAPE";
        case ELECTRIQUE: return "ELECTRIQUE";
    }
    return "?";
}

void places_afficher(const Place t[])
{
    static const char lettre[] = {'N', 'H', 'E'};
    printf("Legende : N=normale H=handicapee E=electrique ; '.'=libre 'X'=occupee\n\n");
    for (int i = 0; i < MAX_PLACES; i++) {
        printf("[%02d%c%c] ", t[i].numero, lettre[t[i].type],
               t[i].etat == OCCUPEE ? 'X' : '.');
        if ((i + 1) % 10 == 0) printf("\n");
    }
    if (MAX_PLACES % 10) printf("\n");
    printf("\nPlaces occupees :\n");
    int any = 0;
    for (int i = 0; i < MAX_PLACES; i++)
        if (t[i].etat == OCCUPEE) {
            printf("  Place %2d (%-10s) : %s\n", t[i].numero,
                   type_place_chaine(t[i].type), t[i].matricule);
            any = 1;
        }
    if (!any) printf("  (aucune)\n");
}