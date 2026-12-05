/* pile.c
 * Choix de la pile (LIFO, liste chaînée) pour les places libres : empiler et
 * dépiler en O(1), pas de taille maximale codée en dur (la borne est
 * MAX_PLACES, garantie par le fait qu'une place n'est empilée que si elle
 * vient d'être libérée). */
#include <stdlib.h>
#include "pile.h"

void pile_init(Pile *p) { p->sommet = NULL; p->taille = 0; }

int empiler(Pile *p, int numero)
{
    NoeudPile *n = malloc(sizeof *n);
    if (!n) return 0;
    n->numero = numero;
    n->suivant = p->sommet;
    p->sommet = n;
    p->taille++;
    return 1;
}

int depiler(Pile *p, int *numero)
{
    if (!p->sommet) return 0;
    NoeudPile *n = p->sommet;
    if (numero) *numero = n->numero;
    p->sommet = n->suivant;
    free(n);
    p->taille--;
    return 1;
}

int pile_vide(const Pile *p) { return p->sommet == NULL; }

void pile_liberer(Pile *p)
{
    while (depiler(p, NULL)) { }
}