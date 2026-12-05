/* abr.c
 * Choix de l'ABR : recherche/insertion/suppression en O(h) (O(log n) en moyenne)
 * et parcours infixe = véhicules triés par matricule, sans tri supplémentaire.
 * Les clés sont comparées avec comparer_matricule() (partie gauche puis droite). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "abr.h"

static NoeudABR *inserer_rec(NoeudABR *r, Vehicule v, int *ok)
{
    if (!r) {
        NoeudABR *n = malloc(sizeof *n);
        if (!n) { *ok = 0; return NULL; }
        n->v = v; n->gauche = n->droit = NULL;
        *ok = 1;
        return n;
    }
    int c = comparer_matricule(v.matricule, r->v.matricule);
    if (c < 0)      r->gauche = inserer_rec(r->gauche, v, ok);
    else if (c > 0) r->droit  = inserer_rec(r->droit,  v, ok);
    else            *ok = 0;                      /* doublon refusé */
    return r;
}

/* ok = 1 si inséré ; 0 si doublon ou mémoire insuffisante */
NoeudABR *abr_inserer(NoeudABR *racine, Vehicule v, int *ok)
{
    int res = 0;
    racine = inserer_rec(racine, v, &res);
    if (ok) *ok = res;
    return racine;
}

Vehicule *abr_rechercher(NoeudABR *r, const char *matricule)
{
    while (r) {
        int c = comparer_matricule(matricule, r->v.matricule);
        if (c == 0) return &r->v;
        r = (c < 0) ? r->gauche : r->droit;
    }
    return NULL;
}

static NoeudABR *supprimer_rec(NoeudABR *r, const char *mat, int *ok)
{
    if (!r) return NULL;
    int c = comparer_matricule(mat, r->v.matricule);
    if (c < 0)      r->gauche = supprimer_rec(r->gauche, mat, ok);
    else if (c > 0) r->droit  = supprimer_rec(r->droit,  mat, ok);
    else {
        *ok = 1;
        if (!r->gauche) { NoeudABR *t = r->droit;  free(r); return t; }
        if (!r->droit)  { NoeudABR *t = r->gauche; free(r); return t; }
        /* deux fils : on remplace par le successeur infixe (min du sous-arbre droit) */
        NoeudABR *s = r->droit;
        while (s->gauche) s = s->gauche;
        char cle[LONG_MATRICULE];
        strcpy(cle, s->v.matricule);
        r->v = s->v;
        int ok2 = 0;
        r->droit = supprimer_rec(r->droit, cle, &ok2);
    }
    return r;
}

NoeudABR *abr_supprimer(NoeudABR *racine, const char *matricule, int *ok)
{
    int res = 0;
    racine = supprimer_rec(racine, matricule, &res);
    if (ok) *ok = res;
    return racine;
}

void abr_parcourir(const NoeudABR *r, void (*f)(const Vehicule *, void *), void *ctx)
{
    if (!r) return;
    abr_parcourir(r->gauche, f, ctx);
    f(&r->v, ctx);
    abr_parcourir(r->droit, f, ctx);
}

static void afficher_cb(const Vehicule *v, void *ctx) { (void)ctx; vehicule_afficher(v); }

void abr_afficher_infixe(const NoeudABR *r)
{
    if (!r) { printf("(aucun vehicule enregistre)\n"); return; }
    vehicule_afficher_entete();
    abr_parcourir(r, afficher_cb, NULL);
}

int abr_compter(const NoeudABR *r)
{
    return r ? 1 + abr_compter(r->gauche) + abr_compter(r->droit) : 0;
}

void abr_liberer(NoeudABR *r)
{
    if (!r) return;
    abr_liberer(r->gauche);
    abr_liberer(r->droit);
    free(r);
}