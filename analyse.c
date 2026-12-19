#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "analyse.h"

/* Affiche les statistiques des logs par niveau */
void analyserStats(Maillon *liste) {
    int total = 0;
    int nbInfo = 0;
    int nbWarning = 0;
    int nbError = 0;
    int nbCritical = 0;
    Maillon *p = liste;

    while (p != NULL) {
        total++;
        if (strcmp(p->donnee.niveau, "INFO") == 0) {
            nbInfo++;
        } else if (strcmp(p->donnee.niveau, "WARNING") == 0) {
            nbWarning++;
        } else if (strcmp(p->donnee.niveau, "ERROR") == 0) {
            nbError++;
        } else if (strcmp(p->donnee.niveau, "CRITICAL") == 0) {
            nbCritical++;
        }
        p = p->suivant;
    }

    printf("=== Statistiques ===\n");
    printf("Total des logs : %d\n", total);
    printf("INFO : %d\n", nbInfo);
    printf("WARNING : %d\n", nbWarning);
    printf("ERROR : %d\n", nbError);
    printf("CRITICAL : %d\n", nbCritical);
}

/* Detecte les IPs dont le nombre d'echecs (ERROR ou CRITICAL) >= seuil */
void detecterIPsSuspectes(Maillon *liste) {
    int seuil;
    int i;
    int nbIPs = 0;
    StatIP *tab = NULL;
    Maillon *p;

    if (liste == NULL) {
        printf("Aucun log disponible.\n");
        return;
    }

    /* Demander le seuil d'alerte */
    printf("Seuil de detection : ");
    if (scanf("%d", &seuil) != 1) {
        printf("Entree invalide.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    while (seuil <= 0) {
        printf("Seuil invalide. Entrez un entier positif : ");
        if (scanf("%d", &seuil) != 1) {
            printf("Entree invalide.\n");
            while (getchar() != '\n');
            return;
        }
        while (getchar() != '\n');
    }

    /* Construire le tableau dynamique des IPs avec leurs echecs */
    p = liste;
    while (p != NULL) {
        if (strcmp(p->donnee.niveau, "ERROR") == 0 ||
            strcmp(p->donnee.niveau, "CRITICAL") == 0) {

            /* Chercher si l'IP existe deja dans le tableau */
            int trouve = 0;
            for (i = 0; i < nbIPs; i++) {
                if (strcmp(tab[i].ip, p->donnee.ip) == 0) {
                    tab[i].nb_echecs++;
                    trouve = 1;
                    break;
                }
            }

            if (!trouve) {
                StatIP *nouveau = (StatIP *)realloc(tab, (nbIPs + 1) * sizeof(StatIP));
                if (nouveau == NULL) {
                    printf("Erreur d'allocation memoire.\n");
                    free(tab);
                    return;
                }
                tab = nouveau;
                strcpy(tab[nbIPs].ip, p->donnee.ip);
                tab[nbIPs].nb_echecs = 1;
                nbIPs++;
            }
        }
        p = p->suivant;
    }

    /* Afficher les IPs suspectes */
    printf("=== IPs suspectes (seuil >= %d) ===\n", seuil);
    int nbSuspectes = 0;
    for (i = 0; i < nbIPs; i++) {
        if (tab[i].nb_echecs >= seuil) {
            printf("%s : %d echecs\n", tab[i].ip, tab[i].nb_echecs);
            nbSuspectes++;
        }
    }
    if (nbSuspectes == 0) {
        printf("Aucune IP suspecte detectee.\n");
    }

    free(tab);
}