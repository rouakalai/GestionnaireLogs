#include <stdio.h>
#include <string.h>
#include "recherche.h"
#include "saisie.h"

void afficherResultat(Log l) {
    printf("%s | %s | %s | %s\n", l.date, l.ip, l.niveau, l.message);
}

void rechercherParIP(Maillon *liste) {
    char ip[16];
    int trouve = 0;

    if (liste == NULL) {
        printf("Aucun log disponible.\n");
        return;
    }

    saisirIPv4(ip);
    while (liste != NULL) {
        if (strcmp(liste->donnee.ip, ip) == 0) {
            afficherResultat(liste->donnee);
            trouve = 1;
        }
        liste = liste->suivant;
    }
    if (trouve == 0) printf("Aucun log trouve.\n");
}

void rechercherParNiveau(Maillon *liste) {
    char niveau[10];
    int trouve = 0;

    if (liste == NULL) {
        printf("Aucun log disponible.\n");
        return;
    }

    saisirNiveauLog(niveau);
    while (liste != NULL) {
        if (strcmp(liste->donnee.niveau, niveau) == 0) {
            afficherResultat(liste->donnee);
            trouve = 1;
        }
        liste = liste->suivant;
    }
    if (trouve == 0) printf("Aucun log trouve.\n");
}

void rechercherParMotCle(Maillon *liste) {
    char mot[101];
    int trouve = 0;

    if (liste == NULL) {
        printf("Aucun log disponible.\n");
        return;
    }

    printf("Mot-cle a chercher.\n");
    saisirMessage(mot);
    while (liste != NULL) {
        if (strstr(liste->donnee.message, mot) != NULL) {
            afficherResultat(liste->donnee);
            trouve = 1;
        }
        liste = liste->suivant;
    }
    if (trouve == 0) printf("Aucun log trouve.\n");
}

void rechercherParDateRange(Maillon *liste) {
    char debut[20], fin[20];
    int trouve = 0;

    if (liste == NULL) {
        printf("Aucun log disponible.\n");
        return;
    }

    printf("Date de debut.\n");
    saisirDateEtHeure(debut);
    printf("Date de fin.\n");
    saisirDateEtHeure(fin);

    if (strcmp(debut, fin) > 0) {
        printf("Erreur : la date de debut est apres la date de fin.\n");
        return;
    }
    while (liste != NULL) {
        if (strcmp(liste->donnee.date, debut) >= 0 && strcmp(liste->donnee.date, fin) <= 0) {
            afficherResultat(liste->donnee);
            trouve = 1;
        }
        liste = liste->suivant;
    }
    if (trouve == 0) printf("Aucun log trouve.\n");
}