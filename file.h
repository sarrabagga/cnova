
#ifndef FILE_H
#define FILE_H
#include "config.h"
#include "datetime.h"

typedef struct {
    char      matricule[LONG_MATRICULE];
    DateHeure arrivee;                       
} ElementFile;

typedef struct NoeudFile {
    ElementFile elt;
    struct NoeudFile *suivant;
} NoeudFile;

typedef struct {
    NoeudFile *tete, *queue;
    int taille;
} File;

void file_init(File *f);
int  enfiler(File *f, const char *matricule, DateHeure arrivee);  
int  defiler(File *f, ElementFile *out);                        
int  file_premier(const File *f, ElementFile *out);               
int  file_vide(const File *f);
int  file_retirer(File *f, const char *matricule);                
long file_temps_attente(const ElementFile *e, DateHeure maintenant);
void file_afficher(const File *f, DateHeure maintenant);
void file_liberer(File *f);

#endif