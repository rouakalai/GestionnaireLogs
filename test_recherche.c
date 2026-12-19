#include "recherche.h"
#include "log.h"
#include "saisie.h"
#include "fichier.h"
#include <stdio.h>
#include <string.h>

void menu_tests(void) {
    int choix;
    Maillon *liste = NULL;

    while (1) {
        printf("\n=== TESTS MODULE 4 (RECHERCHE) ===\n");
        printf("1. Charger un fichier de logs\n");
        printf("2. Rechercher par IP\n");
        printf("3. Rechercher par niveau\n");
        printf("4. Rechercher par mot-cle\n");
        printf("5. Rechercher par plage de dates\n");
        printf("6. Afficher tous les logs\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = saisirMenu(0, 6, "");
        if (choix == 0) break;

        if (choix == 1) {
            char nom[100];
            printf("\nNom du fichier : ");
            if (fgets(nom, sizeof(nom), stdin) == NULL) continue;
            int n = strlen(nom);
            if (n > 0 && nom[n - 1] == '\n') nom[n - 1] = '\0';
            libererListe(liste);
            liste = NULL;
            chargerFichier(nom, &liste);
        }
        else if (choix == 2) {
            printf("\n--- Rechercher par IP ---\n");
            rechercherParIP(liste);
        }
        else if (choix == 3) {
            printf("\n--- Rechercher par niveau ---\n");
            rechercherParNiveau(liste);
        }
        else if (choix == 4) {
            printf("\n--- Rechercher par mot-cle ---\n");
            rechercherParMotCle(liste);
        }
        else if (choix == 5) {
            printf("\n--- Rechercher par plage de dates ---\n");
            rechercherParDateRange(liste);
        }
        else if (choix == 6) {
            printf("\n--- Tous les logs ---\n");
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