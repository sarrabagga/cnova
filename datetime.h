#ifndef DATETIME_H
#define DATETIME_H
#include <stddef.h>

typedef struct {
    int jour, mois, annee, heure, minute;
} DateHeure;

DateHeure dh_maintenant(void);                 
void      dh_avancer_horloge(long minutes);   
int       dh_valide(DateHeure d);
int       dh_parser(const char *texte, DateHeure *d);  
void      dh_formater(DateHeure d, char *buf, size_t taille);
long      dh_vers_minutes(DateHeure d);        
int       comparer_dh(DateHeure a, DateHeure b);        
long      duree_minutes(DateHeure debut, DateHeure fin);

#endif