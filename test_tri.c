#include <stdio.h>
#include <string.h>
#include "log.h"
#include "tri.h"

void creerLogsTest(Maillon **liste) {
    Log l1 = {"2026-11-18 10:42:15", "192.168.1.10", "ERROR", "Echec connexion"};
    Log l2 = {"2026-11-18 09:00:00", "10.0.0.1", "INFO", "Connexion OK"};
    Log l3 = {"2026-11-18 11:00:00", "192.168.1.2", "WARNING", "Avertissement"};
    Log l4 = {"2026-11-18 08:00:00", "172.16.0.5", "CRITICAL", "Alerte critique"};
    Log l5 = {"2026-11-18 10:42:15", "192.168.1.10", "ERROR", "Echec connexion"};

    ajouterLog(liste, l1);
    ajouterLog(liste, l2);
    ajouterLog(liste, l3);
    ajouterLog(liste, l4);
    ajouterLog(liste, l5);
}

void afficherMenu(void) {
    printf("\n=== TESTS MODULE 5 (TRI) ===\n");
    printf("1. Trier par date\n");
    printf("2. Trier par IP\n");
    printf("3. Trier par niveau\n");
    printf("4. Recreer la liste de test\n");
    printf("5. Afficher la liste\n");
    printf("0. Quitter\n");
    printf("Votre choix : ");
}

int main(void) {
    Maillon *liste = NULL;
    int choix;

    creerLogsTest(&liste);

    while (1) {
        afficherMenu();
        scanf("%d", &choix);
        while (getchar() != '\n');

        if (choix == 0) break;
        if (choix == 1) {
            printf("\n--- Tri par date ---\n");
            trierParDate(liste);
            afficherListe(liste);
        } else if (choix == 2) {
            printf("\n--- Tri par IP ---\n");
            trierParIP(liste);
            afficherListe(liste);
        } else if (choix == 3) {
            printf("\n--- Tri par niveau ---\n");
            trierParNiveau(liste);
            afficherListe(liste);
        } else if (choix == 4) {
            libererListe(liste);
            liste = NULL;
            creerLogsTest(&liste);
            printf("Liste recree.\n");
        } else if (choix == 5) {
            printf("\n--- Liste actuelle ---\n");
            afficherListe(liste);
        }
    }

    libererListe(liste);
    printf("\nFin des tests.\n");
    return 0;
}