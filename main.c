/* main.c - Menu principal (administrateur)
 * Option "--echo" : recopie les saisies à l'écran (utile avec une entrée
 * redirigée, voir `make test`). */
#include <stdio.h>
#include <string.h>
#include "ui.h"

static void afficher_menu(void)
{
    printf("\n============ GESTION INTELLIGENTE D'UN PARKING ============\n");
    printf("  1. Entree d'un vehicule\n");
    printf("  2. Sortie d'un vehicule (ticket + facturation)\n");
    printf("  3. Etat des places\n");
    printf("  4. Files d'attente (normale / handicapes / electriques)\n");
    printf("  5. Liste des vehicules enregistres (tri par matricule)\n");
    printf("  6. Rechercher un vehicule\n");
    printf("  7. Statistiques\n");
    printf("  8. Historique des stationnements\n");
    printf("  9. Historique d'un vehicule\n");
    printf(" 10. Annuler l'attente d'un vehicule\n");
    printf(" 11. Supprimer un vehicule du registre\n");
    printf(" 12. Simulation : avancer l'horloge\n");
    printf("  0. Quitter\n");
    printf("===========================================================\n");
}

int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++)
        if (strcmp(argv[i], "--echo") == 0) ui_activer_echo();

    Parking p;
    int charges = parking_init(&p);
    printf("Parking de %d places (%d handicapees, %d electriques, %d normales).\n",
           MAX_PLACES, NB_PLACES_HANDICAPE, NB_PLACES_ELECTRIQUE, NB_PLACES_NORMALE);
    printf("%d stationnement(s) charge(s) depuis l'historique.\n", charges);

    FILE *f = fopen(FICHIER_HISTORIQUE, "a");      /* vérifie que le fichier est inscriptible */
    if (f) fclose(f);
    else printf("ATTENTION : impossible d'ecrire %s (creez le dossier data/).\n",
                FICHIER_HISTORIQUE);

    int choix;
    do {
        afficher_menu();
        choix = lire_entier("Votre choix : ", 0, 12);
        switch (choix) {
            case 1:  ui_entree(&p);               break;
            case 2:  ui_sortie(&p);               break;
            case 3:  ui_places(&p);               break;
            case 4:  ui_files(&p);                break;
            case 5:  ui_liste_vehicules(&p);      break;
            case 6:  ui_recherche_vehicule(&p);   break;
            case 7:  ui_statistiques(&p);         break;
            case 8:  ui_historique(&p);           break;
            case 9:  ui_historique_vehicule(&p);  break;
            case 10: ui_annuler_attente(&p);      break;
            case 11: ui_supprimer_registre(&p);   break;
            case 12: ui_avancer_horloge();        break;
            default: break;
        }
    } while (choix != 0);

    int presents = 0;
    for (int t = 0; t < NB_TYPES_PLACE; t++)
        presents += places_compter_occupees(p.places, (TypePlace)t);
    if (presents > 0)
        printf("Note : %d vehicule(s) encore present(s) ; seul l'historique est sauvegarde.\n",
               presents);

    parking_liberer(&p);
    printf("Au revoir.\n");
    return 0;
}