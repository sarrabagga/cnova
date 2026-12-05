/* ui.c - Interface console
 * Choix : toutes les saisies passent par lire_ligne() (fgets + nettoyage), puis
 * sont converties/validées (strtol, validation du matricule). Cela évite les
 * débordements de tampon et les boucles infinies de scanf sur saisie invalide.
 * Fin de fichier (Ctrl+D / entrée redirigée épuisée) : arrêt propre du programme. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "ui.h"
#include "stats.h"

static int echo_actif = 0;

void ui_activer_echo(void) { echo_actif = 1; }

void lire_ligne(const char *invite, char *buf, size_t taille)
{
    if (invite) { printf("%s", invite); fflush(stdout); }
    if (!fgets(buf, (int)taille, stdin)) {
        printf("\n[fin de saisie]\n");
        exit(0);
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else {                                   /* ligne trop longue : on jette le reste */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    while (len > 0 && isspace((unsigned char)buf[len - 1])) buf[--len] = '\0';
    size_t i = 0;
    while (buf[i] && isspace((unsigned char)buf[i])) i++;
    if (i) memmove(buf, buf + i, len - i + 1);
    if (echo_actif) printf("%s\n", buf);
}

int lire_entier(const char *invite, int min, int max)
{
    char buf[64];
    for (;;) {
        lire_ligne(invite, buf, sizeof buf);
        char *fin;
        errno = 0;
        long v = strtol(buf, &fin, 10);
        if (buf[0] != '\0' && *fin == '\0' && errno == 0 && v >= min && v <= max)
            return (int)v;
        printf("Saisie invalide : entrez un entier entre %d et %d.\n", min, max);
    }
}

int lire_oui_non(const char *invite)
{
    char buf[16];
    for (;;) {
        lire_ligne(invite, buf, sizeof buf);
        char c = (char)tolower((unsigned char)buf[0]);
        if (strcmp(buf, "") != 0 && (c == 'o' || c == 'y')) return 1;
        if (strcmp(buf, "") != 0 && c == 'n') return 0;
        printf("Repondez par o (oui) ou n (non).\n");
    }
}

/* Saisie d'un matricule valide ; ligne vide = annulation. Retourne 1 si saisi. */
static int saisir_matricule(char *mat, size_t taille)
{
    for (;;) {
        lire_ligne("Matricule (NNN TUN NNNN, vide = annuler) : ", mat, taille);
        if (mat[0] == '\0') return 0;
        if (valider_matricule(mat)) return 1;
        printf("Format invalide : 1 a 3 chiffres, TUN, 1 a 4 chiffres (ex : 123 TUN 4567).\n");
    }
}

int ui_saisir_vehicule(Vehicule *v)
{
    char mat[64], proprio[LONG_PROPRIETAIRE + 32];
    if (!saisir_matricule(mat, sizeof mat)) return 0;

    printf("Type : 1) Voiture  2) Moto  3) Camion\n");
    int t = lire_entier("Choix : ", 1, 3) - 1;       /* VOITURE=0, MOTO=1, CAMION=2 */
    int elec = lire_oui_non("Vehicule electrique ? (o/n) : ");
    int pmr  = lire_oui_non("Personne a mobilite reduite ? (o/n) : ");
    do {
        lire_ligne("Proprietaire : ", proprio, sizeof proprio);
    } while (proprio[0] == '\0');

    return creer_vehicule(v, mat, (TypeVehicule)t, elec, pmr, proprio);
}

/* ---------------------------------------------------------------- actions */

void ui_entree(Parking *p)
{
    Vehicule v;
    int info = 0;
    printf("\n--- ENTREE D'UN VEHICULE ---\n");
    if (!ui_saisir_vehicule(&v)) { printf("Operation annulee.\n"); return; }

    ResultatEntree r = entrer_vehicule(p, &v, &info);
    printf("%s\n", message_entree(r));
    if (r == ENTREE_OK)
        printf("  -> Place n°%d (%s) attribuee a %s.\n", info,
               type_place_chaine(p->places[info - 1].type), v.matricule);
    else if (r == ENTREE_ATTENTE)
        printf("  -> Position %d dans la file %s.\n", info,
               type_place_chaine(type_place_requis(&v)));
}

void ui_sortie(Parking *p)
{
    char mat[64];
    SortieInfo info;
    printf("\n--- SORTIE D'UN VEHICULE ---\n");
    if (!saisir_matricule(mat, sizeof mat)) { printf("Operation annulee.\n"); return; }

    ResultatSortie r = sortir_vehicule(p, mat, &info);
    if (r != SORTIE_OK) {
        printf("%s\n", message_sortie(r));
        char norm[LONG_MATRICULE];
        if (normaliser_matricule(mat, norm, sizeof norm)) {
            Vehicule *v = abr_rechercher(p->abr, norm);
            if (v && v->etat == EN_ATTENTE)
                printf("  (ce vehicule est en file d'attente : utilisez l'annulation d'attente)\n");
            else if (v && v->etat == HORS_PARKING)
                printf("  (ce vehicule est deja sorti)\n");
        }
        return;
    }
    afficher_ticket(&info.vehicule, &info.sta);
    if (!info.historique_ok)
        printf("ATTENTION : stationnement non ecrit dans %s (dossier data/ present ?)\n",
               FICHIER_HISTORIQUE);
    if (info.promu)
        printf("\n>> Entree automatique depuis la file : %s -> place n°%d (attente : %ld min)\n",
               info.matricule_promu, info.place_promue, info.attente_promue);
    else
        printf("\n(aucun vehicule en attente pour cette place)\n");
}

void ui_places(const Parking *p)
{
    int occ = 0;
    for (int t = 0; t < NB_TYPES_PLACE; t++) occ += places_compter_occupees(p->places, (TypePlace)t);
    printf("\n--- ETAT DES PLACES (%d/%d occupees) ---\n", occ, MAX_PLACES);
    places_afficher(p->places);
}

void ui_files(const Parking *p)
{
    printf("\n--- FILES D'ATTENTE ---\n");
    parking_afficher_files(p);
}

void ui_liste_vehicules(const Parking *p)
{
    printf("\n--- VEHICULES ENREGISTRES (ordre des matricules) ---\n");
    abr_afficher_infixe(p->abr);
    printf("Total : %d vehicule(s)\n", abr_compter(p->abr));
}

void ui_recherche_vehicule(Parking *p)
{
    char mat[64], norm[LONG_MATRICULE];
    printf("\n--- RECHERCHE D'UN VEHICULE ---\n");
    if (!saisir_matricule(mat, sizeof mat)) { printf("Operation annulee.\n"); return; }
    normaliser_matricule(mat, norm, sizeof norm);
    Vehicule *v = abr_rechercher(p->abr, norm);
    if (!v) { printf("Aucun vehicule %s enregistre.\n", norm); return; }
    vehicule_afficher_entete();
    vehicule_afficher(v);
    if (v->etat == EN_PARKING)
        printf("-> Place n°%d\n", place_chercher_vehicule(p->places, v->matricule));
}

void ui_statistiques(const Parking *p) { stats_afficher(p); }

void ui_historique(const Parking *p)
{
    printf("\n--- HISTORIQUE DES STATIONNEMENTS ---\n");
    historique_afficher(&p->histo);
}

void ui_historique_vehicule(const Parking *p)
{
    char mat[64];
    printf("\n--- HISTORIQUE D'UN VEHICULE ---\n");
    if (!saisir_matricule(mat, sizeof mat)) { printf("Operation annulee.\n"); return; }
    int n = historique_rechercher(&p->histo, mat);
    if (n == 0) printf("Aucun stationnement termine pour ce vehicule.\n");
    else if (n > 0) printf("%d stationnement(s) trouve(s).\n", n);
}

void ui_annuler_attente(Parking *p)
{
    char mat[64];
    printf("\n--- ANNULATION D'UNE ATTENTE ---\n");
    if (!saisir_matricule(mat, sizeof mat)) { printf("Operation annulee.\n"); return; }
    ResultatSortie r = parking_annuler_attente(p, mat);
    if (r == SORTIE_OK) printf("Le vehicule a ete retire de la file d'attente.\n");
    else if (r == SORTIE_ERR_NON_PRESENT) printf("Ce vehicule n'est pas en file d'attente.\n");
    else printf("%s\n", message_sortie(r));
}

void ui_supprimer_registre(Parking *p)
{
    char mat[64];
    printf("\n--- SUPPRESSION DU REGISTRE ---\n");
    if (!saisir_matricule(mat, sizeof mat)) { printf("Operation annulee.\n"); return; }
    if (parking_supprimer_registre(p, mat))
        printf("Vehicule supprime du registre.\n");
    else
        printf("Suppression impossible (vehicule inconnu ou encore present / en attente).\n");
}

void ui_avancer_horloge(void)
{
    printf("\n--- SIMULATION : AVANCER L'HORLOGE ---\n");
    int m = lire_entier("Minutes a ajouter (1-100000) : ", 1, 100000);
    dh_avancer_horloge(m);
    char buf[20];
    dh_formater(dh_maintenant(), buf, sizeof buf);
    printf("Heure simulee : %s\n", buf);
}