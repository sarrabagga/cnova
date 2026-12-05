#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

void file_init(File *f) { 
f->tete = f->queue = NULL; f->taille = 0;
}

int enfiler(File *f, const char *matricule, DateHeure arrivee)
{
    NoeudFile *n = malloc(sizeof *n);
    if (!n) return 0;
    strncpy(n->elt.matricule, matricule, sizeof n->elt.matricule - 1);
    n->elt.matricule[sizeof n->elt.matricule - 1] = '\0';
    n->elt.arrivee = arrivee;
    n->suivant = NULL;
    if (f->queue) f->queue->suivant = n; else f->tete = n;
    f->queue = n;
    f->taille++;
    return 1;
}

int file_premier(const File *f, ElementFile *out)
{
    if (!f->tete) return 0;
    if (out) *out = f->tete->elt;
    return 1;
}

int defiler(File *f, ElementFile *out)
{
    if (!f->tete) return 0;
    NoeudFile *n = f->tete;
    if (out) *out = n->elt;
    f->tete = n->suivant;
    if (!f->tete) f->queue = NULL;
    free(n);
    f->taille--;
    return 1;
}

int file_vide(const File *f) { return f->tete == NULL; }

/* Retire un véhicule du milieu de la file (annulation d'attente) */
int file_retirer(File *f, const char *matricule)
{
    NoeudFile *prec = NULL, *cur = f->tete;
    while (cur && strcmp(cur->elt.matricule, matricule) != 0) {
        prec = cur; cur = cur->suivant;
    }
    if (!cur) return 0;
    if (prec) prec->suivant = cur->suivant; else f->tete = cur->suivant;
    if (cur == f->queue) f->queue = prec;
    free(cur);
    f->taille--;
    return 1;
}

long file_temps_attente(const ElementFile *e, DateHeure maintenant)
{
    long d = duree_minutes(e->arrivee, maintenant);
    return d < 0 ? 0 : d;
}

void file_afficher(const File *f, DateHeure maintenant)
{
    if (file_vide(f)) { printf("  (file vide)\n"); return; }
    int pos = 1;
    char buf[20];
    for (const NoeudFile *n = f->tete; n; n = n->suivant) {
        dh_formater(n->elt.arrivee, buf, sizeof buf);
        printf("  %2d. %-14s arrive le %s - attente : %ld min\n", pos++,
               n->elt.matricule, buf, file_temps_attente(&n->elt, maintenant));
    }
}

void file_liberer(File *f)
{
    while (defiler(f, NULL)) { }
}