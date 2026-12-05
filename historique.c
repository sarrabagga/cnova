#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "historique.h"
#include "vehicule.h"

void historique_init(Historique *h) {
 h->tab = NULL; h->nb = h->capacite = 0;
}

static int ajouter_memoire(Historique *h, const Stationnement *s)
{
    if (h->nb == h->capacite) {
        int nc = h->capacite ? h->capacite * 2 : 16;
        Stationnement *t = realloc(h->tab, (size_t)nc * sizeof *t);
        if (!t) return 0;
        h->tab = t;
        h->capacite = nc;
    }
    h->tab[h->nb++] = *s;
    return 1;
}

/* Retourne le nombre de lignes chargées. Fichier absent = historique vide. */
int historique_charger(Historique *h)
{
    FILE *f = fopen(FICHIER_HISTORIQUE, "r");
    if (!f) return 0;

    char ligne[256];
    int charges = 0, ignorees = 0;
    while (fgets(ligne, sizeof ligne, f)) {
        Stationnement s;
        /* %15[^;] = LONG_MATRICULE - 1 */
        int n = sscanf(ligne, "%15[^;];%d;%d/%d/%d %d:%d;%d/%d/%d %d:%d;%ld;%lf",s.matricule, &s.numero_place,&s.entree.jour, &s.entree.mois, &s.entree.annee,&s.entree.heure, &s.entree.minute,&s.sortie.jour, &s.sortie.mois, &s.sortie.annee,&s.sortie.heure, &s.sortie.minute,&s.duree_attente, &s.montant);
        if (n == 14 && valider_matricule(s.matricule) && ajouter_memoire(h, &s))
            charges++;
        else
            ignorees++;
    }
    fclose(f);
    if (ignorees)
        fprintf(stderr, "[historique] %d ligne(s) invalide(s) ignoree(s)\n", ignorees);
    return charges;
}

/* 1 = OK ; 0 = écriture fichier impossible (mémoire à jour) ; -1 = mémoire */
int historique_ajouter(Historique *h, const Stationnement *s)
{
    if (!ajouter_memoire(h, s)) return -1;
    FILE *f = fopen(FICHIER_HISTORIQUE, "a");
    if (!f) return 0;
    fprintf(f, "%s;%d;%02d/%02d/%04d %02d:%02d;%02d/%02d/%04d %02d:%02d;%ld;%.3f\n",
            s->matricule, s->numero_place,
            s->entree.jour, s->entree.mois, s->entree.annee,
            s->entree.heure, s->entree.minute,
            s->sortie.jour, s->sortie.mois, s->sortie.annee,
            s->sortie.heure, s->sortie.minute,
            s->duree_attente, s->montant);
    fclose(f);
    return 1;
}

void historique_afficher(const Historique *h)
{
    if (h->nb == 0) { printf("(historique vide)\n"); return; }
    stationnement_afficher_entete();
    for (int i = 0; i < h->nb; i++) stationnement_afficher(&h->tab[i]);
    printf("Total : %d stationnement(s)\n", h->nb);
}

int historique_rechercher(const Historique *h, const char *matricule)
{
    char mat[LONG_MATRICULE];
    if (!normaliser_matricule(matricule, mat, sizeof mat)) return -1;
    int trouves = 0;
    for (int i = 0; i < h->nb; i++)
        if (strcmp(h->tab[i].matricule, mat) == 0) {
            if (trouves == 0) stationnement_afficher_entete();
            stationnement_afficher(&h->tab[i]);
            trouves++;
        }
    return trouves;
}

void historique_liberer(Historique *h)
{
    free(h->tab);
    historique_init(h);
}