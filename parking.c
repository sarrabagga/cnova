/* parking.c - Coeur : orchestre ABR, tableau de places, piles, files, historique.
 *
 * Invariants garantis :
 *  - une place est soit dans la pile de son type (libre), soit occupée :
 *    on ne peut donc jamais dépasser MAX_PLACES ;
 *  - un véhicule EN_PARKING a une place + un StationnementEnCours actif ;
 *  - un véhicule EN_ATTENTE est dans exactement une file ;
 *  - les files contiennent des matricules (pas de pointeurs) : le contenu de
 *    l'ABR peut être réorganisé (suppression) sans les invalider. */
#include <stdio.h>
#include <string.h>
#include "parking.h"

int parking_init(Parking *p)
{
    memset(p, 0, sizeof *p);
    places_init(p->places);
    for (int t = 0; t < NB_TYPES_PLACE; t++) {
        pile_init(&p->piles[t]);
        file_init(&p->files[t]);
    }
    /* empile du plus grand au plus petit : le plus petit n° est dépilé en premier */
    for (int i = MAX_PLACES; i >= 1; i--)
        empiler(&p->piles[p->places[i - 1].type], i);

    historique_init(&p->histo);
    int n = historique_charger(&p->histo);
    for (int i = 0; i < p->histo.nb; i++) {        /* restaure "place la plus utilisée" */
        int num = p->histo.tab[i].numero_place;
        if (num >= 1 && num <= MAX_PLACES) p->places[num - 1].nb_utilisations++;
    }
    return n;
}

void parking_liberer(Parking *p)
{
    abr_liberer(p->abr);
    p->abr = NULL;
    for (int t = 0; t < NB_TYPES_PLACE; t++) {
        pile_liberer(&p->piles[t]);
        file_liberer(&p->files[t]);
    }
    historique_liberer(&p->histo);
}

/* Affecte au véhicule une place du type t (dépile). Retourne le n° ou 0. */
static int affecter_depuis_pile(Parking *p, Vehicule *v, TypePlace t,
                                DateHeure now, long attente)
{
    int num;
    if (!depiler(&p->piles[t], &num)) return 0;
    if (!place_affecter(p->places, num, v->matricule)) {
        empiler(&p->piles[t], num);
        return 0;
    }
    stationnement_init(&p->en_cours[num - 1].sta, v->matricule, num, now, attente);
    p->en_cours[num - 1].actif = 1;
    v->etat = EN_PARKING;
    return num;
}

/* Types de places acceptés par un véhicule, par ordre de préférence */
static int types_acceptes(const Vehicule *v, TypePlace out[2])
{
    int n = 0;
    out[n++] = type_place_requis(v);
    if (HANDICAPE_PEUT_UTILISER_NORMALE && out[0] == HANDICAPE) out[n++] = NORMALE;
    return n;
}

ResultatEntree entrer_vehicule(Parking *p, const Vehicule *saisi, int *info)
{
    Vehicule v = *saisi;
    if (!normaliser_matricule(saisi->matricule, v.matricule, sizeof v.matricule))
        return ENTREE_ERR_FORMAT;
    v.etat = HORS_PARKING;

    Vehicule *ref = abr_rechercher(p->abr, v.matricule);
    if (ref) {
        if (ref->etat != HORS_PARKING) return ENTREE_ERR_DOUBLON;
        *ref = v;                       /* véhicule connu qui revient : MAJ des attributs */
    } else {
        int ok;
        p->abr = abr_inserer(p->abr, v, &ok);
        if (!ok) return ENTREE_ERR_MEMOIRE;
        ref = abr_rechercher(p->abr, v.matricule);
    }

    DateHeure now = dh_maintenant();
    TypePlace types[2];
    int nb = types_acceptes(ref, types);
    for (int i = 0; i < nb; i++) {
        int num = affecter_depuis_pile(p, ref, types[i], now, 0);
        if (num) { if (info) *info = num; return ENTREE_OK; }
    }

    /* aucune place : file d'attente du type principal (handicapés / électriques / normale) */
    if (!enfiler(&p->files[types[0]], ref->matricule, now)) return ENTREE_ERR_MEMOIRE;
    ref->etat = EN_ATTENTE;
    if (info) *info = p->files[types[0]].taille;
    return ENTREE_ATTENTE;
}

/* Une place de type 'libre' vient d'être libérée : on sert la file appropriée.
 * Ordre de priorité : si les handicapés peuvent utiliser les places normales,
 * leur file passe AVANT la file normale. Les éléments périmés (véhicule retiré
 * ou plus EN_ATTENTE) sont écartés. */
static int promouvoir(Parking *p, TypePlace libre, DateHeure now, SortieInfo *info)
{
    TypePlace ordre[2];
    int n = 0;
    if (libre == NORMALE && HANDICAPE_PEUT_UTILISER_NORMALE) ordre[n++] = HANDICAPE;
    ordre[n++] = libre;

    for (int i = 0; i < n; i++) {
        File *f = &p->files[ordre[i]];
        ElementFile e;
        while (file_premier(f, &e)) {
            Vehicule *v = abr_rechercher(p->abr, e.matricule);
            if (!v || v->etat != EN_ATTENTE) { defiler(f, NULL); continue; }
            long attente = file_temps_attente(&e, now);
            int num = affecter_depuis_pile(p, v, libre, now, attente);
            if (!num) break;                       /* essaie la file suivante */
            defiler(f, NULL);
            info->promu = 1;
            strcpy(info->matricule_promu, v->matricule);
            info->place_promue = num;
            info->attente_promue = attente;
            return 1;
        }
    }
    return 0;
}

ResultatSortie sortir_vehicule(Parking *p, const char *matricule, SortieInfo *info)
{
    char mat[LONG_MATRICULE];
    memset(info, 0, sizeof *info);
    if (!normaliser_matricule(matricule, mat, sizeof mat)) return SORTIE_ERR_FORMAT;

    Vehicule *v = abr_rechercher(p->abr, mat);
    if (!v) return SORTIE_ERR_INCONNU;
    if (v->etat != EN_PARKING) return SORTIE_ERR_NON_PRESENT;

    int num = place_chercher_vehicule(p->places, mat);
    if (num == 0 || !p->en_cours[num - 1].actif) return SORTIE_ERR_NON_PRESENT;

    DateHeure now = dh_maintenant();
    Stationnement s = p->en_cours[num - 1].sta;
    s.sortie = now;
    s.montant = calculer_montant(v, stationnement_duree(&s));
    info->historique_ok = (historique_ajouter(&p->histo, &s) == 1);

    TypePlace tp = p->places[num - 1].type;
    place_liberer(p->places, num);
    empiler(&p->piles[tp], num);
    p->en_cours[num - 1].actif = 0;
    v->etat = HORS_PARKING;

    info->vehicule = *v;
    info->sta = s;
    info->montant = s.montant;
    promouvoir(p, tp, now, info);
    return SORTIE_OK;
}

/* Retire un véhicule de sa file d'attente (il renonce) */
ResultatSortie parking_annuler_attente(Parking *p, const char *matricule)
{
    char mat[LONG_MATRICULE];
    if (!normaliser_matricule(matricule, mat, sizeof mat)) return SORTIE_ERR_FORMAT;
    Vehicule *v = abr_rechercher(p->abr, mat);
    if (!v) return SORTIE_ERR_INCONNU;
    if (v->etat != EN_ATTENTE) return SORTIE_ERR_NON_PRESENT;
    for (int t = 0; t < NB_TYPES_PLACE; t++)
        if (file_retirer(&p->files[t], mat)) break;
    v->etat = HORS_PARKING;
    return SORTIE_OK;
}

/* Supprime du registre (ABR) un véhicule HORS_PARKING. 1 = supprimé. */
int parking_supprimer_registre(Parking *p, const char *matricule)
{
    char mat[LONG_MATRICULE];
    if (!normaliser_matricule(matricule, mat, sizeof mat)) return 0;
    Vehicule *v = abr_rechercher(p->abr, mat);
    if (!v || v->etat != HORS_PARKING) return 0;
    int ok;
    p->abr = abr_supprimer(p->abr, mat, &ok);
    return ok;
}

void parking_afficher_files(const Parking *p)
{
    static const char *noms[NB_TYPES_PLACE] = {
        "File normale", "File handicapes (PRIORITAIRE)", "File electriques"
    };
    DateHeure now = dh_maintenant();
    for (int t = 0; t < NB_TYPES_PLACE; t++) {
        printf("%s (%d en attente)\n", noms[t], p->files[t].taille);
        file_afficher(&p->files[t], now);
    }
}

const char *message_entree(ResultatEntree r)
{
    switch (r) {
        case ENTREE_OK:          return "Vehicule entre dans le parking.";
        case ENTREE_ATTENTE:     return "Parking complet pour ce type : vehicule place en file d'attente.";
        case ENTREE_ERR_FORMAT:  return "Matricule invalide (format attendu : NNN TUN NNNN).";
        case ENTREE_ERR_DOUBLON: return "Ce vehicule est deja dans le parking ou en attente.";
        case ENTREE_ERR_MEMOIRE: return "Memoire insuffisante.";
    }
    return "Erreur inconnue.";
}

const char *message_sortie(ResultatSortie r)
{
    switch (r) {
        case SORTIE_OK:             return "Sortie enregistree.";
        case SORTIE_ERR_FORMAT:     return "Matricule invalide (format attendu : NNN TUN NNNN).";
        case SORTIE_ERR_INCONNU:    return "Vehicule inconnu.";
        case SORTIE_ERR_NON_PRESENT:return "Operation impossible : le vehicule n'est pas dans l'etat requis.";
    }
    return "Erreur inconnue.";
}