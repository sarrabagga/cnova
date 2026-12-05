/* stationnement.c - Un séjour (entrée, sortie, attente, montant) */
#include <stdio.h>
#include <string.h>
#include "stationnement.h"

void stationnement_init(Stationnement *s, const char *matricule, int place,
                        DateHeure entree, long attente)
{
    DateHeure zero = {0, 0, 0, 0, 0};
    strncpy(s->matricule, matricule, sizeof s->matricule - 1);
    s->matricule[sizeof s->matricule - 1] = '\0';
    s->numero_place = place;
    s->entree = entree;
    s->sortie = zero;
    s->duree_attente = attente;
    s->montant = 0.0;
}

long stationnement_duree(const Stationnement *s)
{
    long d = duree_minutes(s->entree, s->sortie);
    return d < 0 ? 0 : d;
}

void stationnement_afficher_entete(void)
{
    printf("%-14s %-6s %-17s %-17s %-9s %-9s %-10s\n", "Matricule", "Place",
           "Entree", "Sortie", "Duree", "Attente", "Montant");
    printf("-----------------------------------------------------------------------------------\n");
}

void stationnement_afficher(const Stationnement *s)
{
    char e[20], so[20];
    dh_formater(s->entree, e, sizeof e);
    dh_formater(s->sortie, so, sizeof so);
    printf("%-14s %-6d %-17s %-17s %4ld min  %4ld min  %7.3f TND\n",
           s->matricule, s->numero_place, e, so,
           stationnement_duree(s), s->duree_attente, s->montant);
}