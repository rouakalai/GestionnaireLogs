#include "fichier.h"
#include "log.h"
#include "saisie.h"
#include <stdio.h>
#include <string.h>

void menu_tests(void) {
    int choix;
    Maillon *liste = NULL;

    while (1) {
        printf("\n=== TESTS MODULE 3 (FICHIER) ===\n");
        printf("1. Creer un fichier de test\n");
        printf("2. Tester chargerFichier\n");
        printf("3. Tester sauvegarderFichier\n");
        printf("4. Afficher la liste des logs\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = saisirMenu(0, 4, "");
        if (choix == 0) break;

        if (choix == 1) {
            FILE *f;
            printf("\n--- Creer un fichier de test ---\n");
            f = fopen("logs_test.txt", "w");
            if (f == NULL) {
                printf("Erreur : impossible de creer le fichier\n");
            } else {
                fprintf(f, "2026-11-18 10:42:15;192.168.1.10;ERROR;Echec de connexion SSH\n");
                fprintf(f, "2026-11-18 11:00:00;10.0.0.1;INFO;Connexion reussie\n");
                fprintf(f, "2026-11-18 11:30:00;172.16.0.5;WARNING;Tentative de connexion suspecte\n");
                fprintf(f, "ligne invalide\n");
                fprintf(f, "2026-11-18 12:00:00;255.255.255.255;CRITICAL;Attaque detectee\n");
                fclose(f);
                printf("Fichier logs_test.txt cree avec succes.\n");
            }
        }
        else if (choix == 2) {
            char nom[100];
            printf("\n--- Tester chargerFichier ---\n");
            printf("Nom du fichier : ");
            if (fgets(nom, sizeof(nom), stdin) == NULL) continue;
            int n = strlen(nom);
            if (n > 0 && nom[n - 1] == '\n') nom[n - 1] = '\0';
            libererListe(liste);
            liste = NULL;
            chargerFichier(nom, &liste);
        }
        else if (choix == 3) {
            char nom[100];
            printf("\n--- Tester sauvegarderFichier ---\n");
            if (liste == NULL) {
                printf("La liste est vide, rien a sauvegarder.\n");
            } else {
                printf("Nom du fichier : ");
                if (fgets(nom, sizeof(nom), stdin) == NULL) continue;
                int n = strlen(nom);
                if (n > 0 && nom[n - 1] == '\n') nom[n - 1] = '\0';
                sauvegarderFichier(nom, liste);
            }
        }
        else if (choix == 4) {
            printf("\n--- Liste des logs ---\n");
            afficherListe(liste);
        }
    }

    libererListe(liste);
    printf("\nFin des tests.\n");
}

int main(void) {
    menu_tests();
    return 0;
}