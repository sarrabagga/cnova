/* pile.h - Pile (liste chaînée) des numéros de places libres */
#ifndef PILE_H
#define PILE_H

typedef struct NoeudPile {
    int numero;
    struct NoeudPile *suivant;
} NoeudPile;

typedef struct {
    NoeudPile *sommet;
    int taille;
} Pile;

void pile_init(Pile *p);
int  empiler(Pile *p, int numero);       /* 1 = OK, 0 = échec mémoire */
int  depiler(Pile *p, int *numero);      /* 1 = OK, 0 = pile vide     */
int  pile_vide(const Pile *p);
void pile_liberer(Pile *p);

#endif