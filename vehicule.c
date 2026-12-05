/* vehicule.c
 * Matricule tunisien "NNN TUN NNNN" : 1-3 chiffres, TUN, 1-4 chiffres.
 * Choix : on extrait les deux parties numériques pour (1) valider le format et
 * (2) comparer d'abord la partie gauche puis la droite (clé de l'ABR).
 * Conséquence : "007 TUN 0012" et "7 TUN 12" désignent le même véhicule ;
 * normaliser_matricule() produit la forme canonique stockée partout. */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "vehicule.h"

int extraire_matricule(const char *m, int *gauche, int *droite)
{
    const char *p = m;
    int n = 0, g = 0, d = 0;

    if (!m) return 0;
    while (isdigit((unsigned char)*p)) {
        g = g * 10 + (*p - '0'); p++;
        if (++n > 3) return 0;
    }
    if (n < 1 || *p != ' ') return 0;
    p++;
    if (toupper((unsigned char)p[0]) != 'T' || toupper((unsigned char)p[1]) != 'U' ||
        toupper((unsigned char)p[2]) != 'N') return 0;
    p += 3;
    if (*p != ' ') return 0;
    p++;
    n = 0;
    while (isdigit((unsigned char)*p)) {
        d = d * 10 + (*p - '0'); p++;
        if (++n > 4) return 0;
    }
    if (n < 1 || *p != '\0') return 0;
    if (gauche) *gauche = g;
    if (droite) *droite = d;
    return 1;
}

int valider_matricule(const char *m)
{
    return extraire_matricule(m, NULL, NULL);
}

int normaliser_matricule(const char *in, char *out, size_t taille)
{
    int g, d;
    if (!extraire_matricule(in, &g, &d)) return 0;
    snprintf(out, taille, "%d TUN %d", g, d);
    return 1;
}

int comparer_matricule(const char *a, const char *b)
{
    int ga, da, gb, db;
    if (!extraire_matricule(a, &ga, &da) || !extraire_matricule(b, &gb, &db))
        return strcmp(a, b);                     /* repli pour entrées invalides */
    if (ga != gb) return (ga > gb) - (ga < gb);
    return (da > db) - (da < db);
}

int creer_vehicule(Vehicule *v, const char *matricule, TypeVehicule type,
                   int electrique, int handicape, const char *proprietaire)
{
    if (!v || !proprietaire || proprietaire[0] == '\0') return 0;
    if (!normaliser_matricule(matricule, v->matricule, sizeof v->matricule)) return 0;
    v->type = type;
    v->electrique = electrique ? 1 : 0;
    v->handicape = handicape ? 1 : 0;
    strncpy(v->proprietaire, proprietaire, sizeof v->proprietaire - 1);
    v->proprietaire[sizeof v->proprietaire - 1] = '\0';
    v->etat = HORS_PARKING;
    return 1;
}

const char *type_vehicule_chaine(TypeVehicule t)
{
    switch (t) {
        case VOITURE: return "VOITURE";
        case MOTO:    return "MOTO";
        case CAMION:  return "CAMION";
    }
    return "?";
}

const char *etat_vehicule_chaine(EtatVehicule e)
{
    switch (e) {
        case EN_PARKING:   return "EN_PARKING";
        case EN_ATTENTE:   return "EN_ATTENTE";
        case HORS_PARKING: return "HORS_PARKING";
    }
    return "?";
}

void vehicule_afficher_entete(void)
{
    printf("%-14s %-8s %-5s %-5s %-20s %-12s\n",
           "Matricule", "Type", "Elec.", "PMR", "Proprietaire", "Etat");
    printf("--------------------------------------------------------------------\n");
}

void vehicule_afficher(const Vehicule *v)
{
    printf("%-14s %-8s %-5s %-5s %-20s %-12s\n",
           v->matricule, type_vehicule_chaine(v->type),
           v->electrique ? "oui" : "non", v->handicape ? "oui" : "non",
           v->proprietaire, etat_vehicule_chaine(v->etat));
}