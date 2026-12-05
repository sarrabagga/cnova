/* stats.c - Statistiques
 * Choix : une structure Stats calculée en une fois (séparation calcul / affichage)
 * à partir de : tableau des places (occupation), ABR (présents/en attente par
 * type, via parcours + callback), historique (durées, attentes, CA), compteur
 * nb_utilisations de chaque place (place la plus utilisée). */
#include <stdio.h>
#include <string.h>
#include "stats.h"

static void compter_cb(const Vehicule *v, void *ctx)
{
    Stats *s = ctx;
    if (v->etat == EN_PARKING) {
        s->presents[v->type]++;
        if (v->electrique) s->presents_elec++;
        if (v->handicape)  s->presents_handi++;
    } else if (v->etat == EN_ATTENTE) {
        s->attente[v->type]++;
        if (v->electrique) s->attente_elec++;
        if (v->handicape)  s->attente_handi++;
    }
}

void stats_calculer(const Parking *p, Stats *s)
{
    memset(s, 0, sizeof *s);
    int occ_total = 0;
    for (int t = 0; t < NB_TYPES_PLACE; t++) {
        s->total[t]    = places_compter_total(p->places, (TypePlace)t);
        s->occupees[t] = places_compter_occupees(p->places, (TypePlace)t);
        s->en_file[t]  = p->files[t].taille;
        s->taux_type[t] = s->total[t] ? 100.0 * s->occupees[t] / s->total[t] : 0.0;
        occ_total += s->occupees[t];
    }
    s->taux_global = 100.0 * occ_total / MAX_PLACES;

    abr_parcourir(p->abr, compter_cb, s);

    double somme_duree = 0, somme_att = 0, somme_att_ceux = 0;
    int nb_att = 0;
    for (int i = 0; i < p->histo.nb; i++) {
        const Stationnement *st = &p->histo.tab[i];
        somme_duree += (double)stationnement_duree(st);
        somme_att   += (double)st->duree_attente;
        if (st->duree_attente > 0) { somme_att_ceux += (double)st->duree_attente; nb_att++; }
        s->chiffre_affaires += st->montant;
    }
    s->nb_stationnements = p->histo.nb;
    if (p->histo.nb > 0) {
        s->duree_moyenne = somme_duree / p->histo.nb;
        s->attente_moyenne = somme_att / p->histo.nb;
    }
    if (nb_att > 0) s->attente_moyenne_attendus = somme_att_ceux / nb_att;

    for (int i = 0; i < MAX_PLACES; i++)
        if (p->places[i].nb_utilisations > s->utilisations_max) {
            s->utilisations_max = p->places[i].nb_utilisations;
            s->place_max = p->places[i].numero;
        }
}

void stats_afficher(const Parking *p)
{
    Stats s;
    stats_calculer(p, &s);

    printf("\n=========== STATISTIQUES DU PARKING ===========\n");
    printf("Taux d'occupation global : %.1f %%\n\n", s.taux_global);
    for (int t = 0; t < NB_TYPES_PLACE; t++)
        printf("  Places %-10s : %2d/%2d occupees (%5.1f %%) - %d en file d'attente\n",
               type_place_chaine((TypePlace)t), s.occupees[t], s.total[t],
               s.taux_type[t], s.en_file[t]);

    printf("\nVehicules presents / en attente par type :\n");
    for (int t = 0; t < NB_TYPES_VEHICULE; t++)
        printf("  %-8s : %d present(s), %d en attente\n",
               type_vehicule_chaine((TypeVehicule)t), s.presents[t], s.attente[t]);
    printf("  Electriques : %d present(s), %d en attente\n", s.presents_elec, s.attente_elec);
    printf("  PMR         : %d present(s), %d en attente\n", s.presents_handi, s.attente_handi);

    printf("\nStationnements termines : %d\n", s.nb_stationnements);
    printf("  Duree moyenne de stationnement : %.1f min\n", s.duree_moyenne);
    printf("  Temps d'attente moyen (tous)   : %.1f min\n", s.attente_moyenne);
    printf("  Temps d'attente moyen (ceux qui ont attendu) : %.1f min\n",
           s.attente_moyenne_attendus);
    printf("  Chiffre d'affaires total       : %.3f TND\n", s.chiffre_affaires);
    if (s.place_max)
        printf("  Place la plus utilisee         : n°%d (%d utilisation(s))\n",
               s.place_max, s.utilisations_max);
    else
        printf("  Place la plus utilisee         : (aucune utilisation)\n");
    printf("===============================================\n");
}