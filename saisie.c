#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "saisie.h"

/* Lit une ligne et enleve le '\n' */
void lireLigne(char s[]) {
    int n;
    if (fgets(s, 200, stdin) == NULL) exit(0);
    n = strlen(s);
    if (n > 0 && s[n - 1] == '\n') s[n - 1] = '\0';
}

void saisirIPv4(char *ipv4) {
    char s[200], x;
    int a, b, c, d;
    while (1) {
        printf("Entrez une adresse IPv4 (xxx.xxx.xxx.xxx): ");
        lireLigne(s);
        /* il faut exactement 4 nombres, et rien apres (x) */
        if (strlen(s) <= 15 && sscanf(s, "%d.%d.%d.%d%c", &a, &b, &c, &d, &x) == 4) {
            if (a >= 0 && a <= 255 && b >= 0 && b <= 255 &&
                c >= 0 && c <= 255 && d >= 0 && d <= 255) {
                strcpy(ipv4, s);
                return;
            }
        }
        printf("Adresse IP invalide.\n");
    }
}

void saisirDateEtHeure(char *dateEtHeure) {
    char s[200];
    int annee, mois, jour, h, m, sec, maxJour;
    while (1) {
        printf("Entrez la date et l'heure (AAAA-MM-JJ HH:MM:SS): ");
        lireLigne(s);
        if (strlen(s) == 19 &&
            sscanf(s, "%d-%d-%d %d:%d:%d", &annee, &mois, &jour, &h, &m, &sec) == 6) {

            /* nombre de jours dans le mois */
            maxJour = 31;
            if (mois == 4 || mois == 6 || mois == 9 || mois == 11) maxJour = 30;
            if (mois == 2) {
                maxJour = 28;
                if ((annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0) maxJour = 29;
            }

            if (mois >= 1 && mois <= 12 && jour >= 1 && jour <= maxJour &&
                h >= 0 && h <= 23 && m >= 0 && m <= 59 && sec >= 0 && sec <= 59) {
                strcpy(dateEtHeure, s);
                return;
            }
        }
        printf("Date invalide.\n");
    }
}

int saisirMenu(int min, int max, const char *menu) {
    char s[200];
    int choix;
    while (1) {
        printf("%s", menu);
        lireLigne(s);
        if (sscanf(s, "%d", &choix) == 1 && choix >= min && choix <= max)
            return choix;
        printf("Choix invalide. Choisissez entre %d et %d.\n", min, max);
    }
}

void saisirNiveauLog(char *niveauLog) {
    int choix = saisirMenu(1, 4,
        "Niveau de gravite :\n1. INFO\n2. WARNING\n3. ERROR\n4. CRITICAL\n");
    if (choix == 1) strcpy(niveauLog, "INFO");
    if (choix == 2) strcpy(niveauLog, "WARNING");
    if (choix == 3) strcpy(niveauLog, "ERROR");
    if (choix == 4) strcpy(niveauLog, "CRITICAL");
}

void saisirMessage(char *message) {
    char s[200];
    while (1) {
        printf("Entrez le message de log: ");
        lireLigne(s);
        if (strlen(s) >= 1 && strlen(s) <= 100 && strchr(s, ';') == NULL) {
            strcpy(message, s);
            return;
        }
        printf("Message invalide (1 a 100 caracteres, sans ';').\n");
    }
}

int saisirLogComplet(Log *log) {
    if (log == NULL) return 0;
    printf("=== Saisie d'un nouveau log ===\n");
    saisirIPv4(log->ip);
    saisirDateEtHeure(log->date);
    saisirNiveauLog(log->niveau);
    saisirMessage(log->message);
    printf("Log saisi avec succes.\n");
    return 1;
}