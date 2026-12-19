#include <stdio.h>
#include <string.h>
#include "tri.h"

/* INFO=1, WARNING=2, ERROR=3, CRITICAL=4 */
int valeurNiveau(char *niveau) {
    if (strcmp(niveau, "INFO") == 0) return 1;
    if (strcmp(niveau, "WARNING") == 0) return 2;
    if (strcmp(niveau, "ERROR") == 0) return 3;
    return 4;
}

/* Retourne 1 si l'IP a est plus grande que l'IP b */
int ipPlusGrande(char *a, char *b) {
    int a1, a2, a3, a4, b1, b2, b3, b4;
    sscanf(a, "%d.%d.%d.%d", &a1, &a2, &a3, &a4);
    sscanf(b, "%d.%d.%d.%d", &b1, &b2, &b3, &b4);
    if (a1 != b1) return a1 > b1;
    if (a2 != b2) return a2 > b2;
    if (a3 != b3) return a3 > b3;
    return a4 > b4;
}

/* Tri a bulles. choix : 1 = date, 2 = IP, 3 = niveau */
void trier(Maillon *liste, int choix) {
    Maillon *p;
    Log temp;
    int echange = 1, plusGrand;

    while (echange == 1) {
        echange = 0;
        p = liste;
        while (p != NULL && p->suivant != NULL) {
            if (choix == 1)
                plusGrand = strcmp(p->donnee.date, p->suivant->donnee.date) > 0;
            else if (choix == 2)
                plusGrand = ipPlusGrande(p->donnee.ip, p->suivant->donnee.ip);
            else
                plusGrand = valeurNiveau(p->donnee.niveau) > valeurNiveau(p->suivant->donnee.niveau);

            if (plusGrand) {
                temp = p->donnee;
                p->donnee = p->suivant->donnee;
                p->suivant->donnee = temp;
                echange = 1;
            }
            p = p->suivant;
        }
    }
}

void trierParDate(Maillon *liste) {
    trier(liste, 1);
}

void trierParIP(Maillon *liste) {
    trier(liste, 2);
}

void trierParNiveau(Maillon *liste) {
    trier(liste, 3);
}