/* tarif.h - Module C : facturation */
#ifndef TARIF_H
#define TARIF_H
#include "vehicule.h"
#include "stationnement.h"

double tarif_horaire(const Vehicule *v);
double calculer_montant(const Vehicule *v, long duree_minutes);
void   afficher_ticket(const Vehicule *v, const Stationnement *s);

#endif