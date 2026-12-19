#include <stdio.h>
#include <string.h>
#include "log.h"
#include "rapport.h"

void creerLogsTest(Maillon **liste) {
    Log tests[8] = {
        {"2026-11-18 08:00:00", "192.168.1.10", "ERROR", "Echec connexion SSH"},
        {"2026-11-18 09:00:00", "10.0.0.1", "INFO", "Connexion OK"},
        {"2026-11-18 09:30:00", "192.168.1.10", "CRITICAL", "Alerte critique"},
        {"2026-11-18 10:00:00", "172.16.0.5", "ERROR", "Echec connexion SSH"},
        {"2026-11-18 10:15:00", "192.168.1.10", "WARNING", "Tentative suspecte"},
        {"2026-11-18 10:30:00", "192.168.1.10", "ERROR", "Echec connexion SSH"},
        {"2026-11-18 10:45:00", "192.168.1.10", "CRITICAL", "Intrusion detectee"},
        {"2026-11-18 11:00:00", "10.0.0.1", "INFO", "Deconnexion"}
    };
    int i;

    for (i = 0; i < 8; i++) {
        ajouterLog(liste, tests[i]);
    }
}

int main(void) {
    Maillon *liste = NULL;
    int choix;
    char nom[100];

    creerLogsTest(&liste);

    do {
        printf("\n=== TESTS MODULE 7 (RAPPORT) ===\n");
        printf("1. Exporter le rapport d'alertes\n");
        printf("2. Afficher la liste\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        choix = -1;
        scanf("%d", &choix);
        while (getchar() != '\n');

        if (choix == 1) {
            printf("Nom du fichier : ");
            if (fgets(nom, sizeof(nom), stdin) == NULL) continue;
            int n = strlen(nom);
            if (n > 0 && nom[n - 1] == '\n') nom[n - 1] = '\0';
            exporterRapportAlertes(liste, nom);
        } else if (choix == 2) {
            printf("\n--- Liste actuelle ---\n");
            afficherListe(liste);
        }
    } while (choix != 0);

    libererListe(liste);
    printf("\nFin des tests.\n");
    return 0;
}