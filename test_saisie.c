#include "saisie.h"
#include "log.h"
#include <stdio.h>
#include <string.h>

void menu_tests(void) {
    int choix;
    while (1) {
        printf("\n=== TESTS MODULE 2 (SAISIE) ===\n");
        printf("1. Tester saisirIPv4\n");
        printf("2. Tester saisirDateEtHeure\n");
        printf("3. Tester saisirNiveauLog\n");
        printf("4. Tester saisirMessage\n");
        printf("5. Tester saisirLogComplet\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = saisirMenu(0, 5, "");
        if (choix == 0) break;

        if (choix == 1) {
            char ip[16];
            printf("\n--- Test saisirIPv4 ---\n");
            saisirIPv4(ip);
            printf("IP saisie : %s\n", ip);
        }
        else if (choix == 2) {
            char date[20];
            printf("\n--- Test saisirDateEtHeure ---\n");
            saisirDateEtHeure(date);
            printf("Date saisie : %s\n", date);
        }
        else if (choix == 3) {
            char niveau[10];
            printf("\n--- Test saisirNiveauLog ---\n");
            saisirNiveauLog(niveau);
            printf("Niveau saisi : %s\n", niveau);
        }
        else if (choix == 4) {
            char msg[110];
            printf("\n--- Test saisirMessage ---\n");
            saisirMessage(msg);
            printf("Message saisi : %s\n", msg);
        }
        else if (choix == 5) {
            Log log;
            printf("\n--- Test saisirLogComplet ---\n");
            saisirLogComplet(&log);
            printf("Log complet :\n");
            printf("  date   : %s\n", log.date);
            printf("  ip     : %s\n", log.ip);
            printf("  niveau : %s\n", log.niveau);
            printf("  message: %s\n", log.message);
        }
    }
    printf("\nFin des tests.\n");
}

int main(void) {
    menu_tests();
    return 0;
}
