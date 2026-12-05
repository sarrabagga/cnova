/* tarif.c - Module C : facturation
 * Besoin : calculer le montant à payer à la sortie.
 * Choix : un tableau de tarifs indexé par TypeVehicule (accès O(1), ajout d'un
 * type = une ligne) + coefficients multiplicatifs (PMR réduit, électrique majoré).
 * Facturation par heure commencée, minimum 1 heure.
 * Si un véhicule est à la fois PMR et électrique : tarif réduit (PMR prioritaire,
 * cohérent avec l'attribution de place). */
#include <stdio.h>
#include "tarif.h"

static const double TARIFS_HORAIRES[NB_TYPES_VEHICULE] = {
    [VOITURE] = TARIF_VOITURE,
    [MOTO]    = TARIF_MOTO,
    [CAMION]  = TARIF_CAMION
};

double tarif_horaire(const Vehicule *v)
{
    double t = TARIFS_HORAIRES[v->type];
    if (v->handicape)       t *= COEF_HANDICAPE;
    else if (v->electrique) t *= COEF_ELECTRIQUE;
    return t;
}

double calculer_montant(const Vehicule *v, long duree)
{
    if (duree < 0) duree = 0;
    long heures = (duree + 59) / 60;       /* heure commencée = heure due */
    if (heures < 1) heures = 1;
    return heures * tarif_horaire(v);
}

void afficher_ticket(const Vehicule *v, const Stationnement *s)
{
    char e[20], so[20];
    long d = stationnement_duree(s);
    long h = (d + 59) / 60;
    if (h < 1) h = 1;
    dh_formater(s->entree, e, sizeof e);
    dh_formater(s->sortie, so, sizeof so);

    printf("\n==========================================\n");
    printf("            TICKET DE SORTIE\n");
    printf("==========================================\n");
    printf(" Matricule   : %s\n", v->matricule);
    printf(" Type        : %s%s%s\n", type_vehicule_chaine(v->type),
           v->electrique ? " (electrique)" : "", v->handicape ? " (PMR)" : "");
    printf(" Proprietaire: %s\n", v->proprietaire);
    printf(" Place n°    : %d\n", s->numero_place);
    printf(" Entree      : %s\n", e);
    printf(" Sortie      : %s\n", so);
    printf(" Duree       : %ld h %02ld min (%ld h facturee%s)\n",
           d / 60, d % 60, h, h > 1 ? "s" : "");
    printf(" Attente file: %ld min\n", s->duree_attente);
    printf(" Tarif horaire: %.3f TND\n", tarif_horaire(v));
    printf("------------------------------------------\n");
    printf(" MONTANT A PAYER : %.3f TND\n", s->montant);
    printf("==========================================\n");
}