#include <stdio.h>
#include <time.h>
#include "datetime.h"

static long decalage_minutes = 0;

DateHeure dh_maintenant(void)
{
    time_t t = time(NULL);
    t += (time_t)(decalage_minutes * 60);
    struct tm *lt = localtime(&t);
    DateHeure d = {1, 1, 1970, 0, 0};
    if (lt) {
        d.jour = lt->tm_mday;   
		d.mois = lt->tm_mon + 1;
        d.annee = lt->tm_year + 1900;
        d.heure = lt->tm_hour; 
		d.minute = lt->tm_min;
    }
    return d;
}

void dh_avancer_horloge(long minutes) { decalage_minutes += minutes; }

static int est_bissextile(int a) { return (a % 4 == 0 && a % 100 != 0) || a % 400 == 0; }

int dh_valide(DateHeure d)
{
    static const int jm[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (d.mois < 1 || d.mois > 12 || d.annee < 1970 || d.annee > 9999) return 0;
    int max = jm[d.mois - 1] + (d.mois == 2 && est_bissextile(d.annee));
    return d.jour >= 1 && d.jour <= max &&
           d.heure >= 0 && d.heure <= 23 && d.minute >= 0 && d.minute <= 59;
}

int dh_parser(const char *texte, DateHeure *d)
{
    DateHeure t;
    if (sscanf(texte, "%d/%d/%d %d:%d", &t.jour, &t.mois, &t.annee,
               &t.heure, &t.minute) != 5 || !dh_valide(t))
        return 0;
    *d = t;
    return 1;
}

void dh_formater(DateHeure d, char *buf, size_t taille)
{
    snprintf(buf, taille, "%02d/%02d/%04d %02d:%02d",
             d.jour, d.mois, d.annee, d.heure, d.minute);
}

static long jours_depuis_epoque(int y, int m, int d)
{
    y -= (m <= 2);
    long era = (y >= 0 ? y : y - 399) / 400;
    long yoe = y - era * 400;
    long doy = (153L * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

long dh_vers_minutes(DateHeure d)
{
    return jours_depuis_epoque(d.annee, d.mois, d.jour) * 1440L+ d.heure * 60L + d.minute;
}

int comparer_dh(DateHeure a, DateHeure b)
{
    long x = dh_vers_minutes(a), y = dh_vers_minutes(b);
    return (x > y) - (x < y);
}

long duree_minutes(DateHeure debut, DateHeure fin)
{
    return dh_vers_minutes(fin) - dh_vers_minutes(debut);
}