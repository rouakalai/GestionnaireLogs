#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rapport.h"

void exporterRapportAlertes(Maillon *liste, const char *nomFichier) {
    FILE *f;
    int seuil;
    int i;
    int nbIPs = 0;
    StatIP *tab = NULL;
    Maillon *p;
    int nbSuspectes = 0;

    if (liste == NULL) {
        printf("Aucun log disponible.\n");
        return;
    }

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

    p = liste;
    while (p != NULL) {
        if (strcmp(p->donnee.niveau, "ERROR") == 0 ||
            strcmp(p->donnee.niveau, "CRITICAL") == 0) {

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

    f = fopen(nomFichier, "w");
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire dans le fichier %s\n", nomFichier);
        free(tab);
        return;
    }

    fprintf(f, "=== RAPPORT D'ALERTES ===\n");
    fprintf(f, "Seuil : %d\n", seuil);
    fprintf(f, "IP suspectes :\n");

    for (i = 0; i < nbIPs; i++) {
        if (tab[i].nb_echecs >= seuil) {
            fprintf(f, "%s : %d echecs\n", tab[i].ip, tab[i].nb_echecs);
            nbSuspectes++;
        }
    }

    if (nbSuspectes == 0) {
        fprintf(f, "Aucune IP suspecte detectee.\n");
    }

    fclose(f);
    free(tab);
    printf("Rapport exporte dans %s\n", nomFichier);
}