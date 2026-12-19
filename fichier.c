#include "fichier.h"

int chargerFichier(const char *nomFichier, Maillon **liste) {
    FILE *f;
    char ligne[300];
    Log log;
    int nb_logs = 0;

    f = fopen(nomFichier, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nomFichier);
        return 0;
    }

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        /* format : date;ip;niveau;message */
        if (sscanf(ligne, "%19[^;];%15[^;];%9[^;];%100[^\n]",
                   log.date, log.ip, log.niveau, log.message) == 4) {
            ajouterLog(liste, log);
            nb_logs++;
        } else {
            printf("Ligne ignoree : %s", ligne);
        }
    }

    fclose(f);
    printf("%d logs charges depuis %s\n", nb_logs, nomFichier);
    return nb_logs;
}

int sauvegarderFichier(const char *nomFichier, Maillon *liste) {
    FILE *f;
    int nb_logs = 0;

    f = fopen(nomFichier, "w");
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire dans le fichier %s\n", nomFichier);
        return 0;
    }

    while (liste != NULL) {
        fprintf(f, "%s;%s;%s;%s\n",
                liste->donnee.date,
                liste->donnee.ip,
                liste->donnee.niveau,
                liste->donnee.message);
        liste = liste->suivant;
        nb_logs++;
    }

    fclose(f);
    printf("%d logs saves dans %s\n", nb_logs, nomFichier);
    return nb_logs;
}