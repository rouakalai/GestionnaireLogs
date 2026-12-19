#include "log.h"

Maillon* creerMaillon(Log log) {
    Maillon* nouveau = (Maillon*)malloc(sizeof(Maillon));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur d'allocation de mémoire\n");
        exit(1);
    }
    nouveau->donnee = log;
    nouveau->suivant = NULL;
    return nouveau;
}

void libererListe(Maillon* liste) {
    Maillon* temp;
    while (liste != NULL) {
        temp = liste;
        liste = liste->suivant;
        free(temp);
    }
}

void ajouterLog(Maillon** liste, Log log) {
    Maillon* nouveau = creerMaillon(log);
    nouveau->suivant = *liste;
    *liste = nouveau;
}

void afficherListe(Maillon* liste) {
    if (liste == NULL) {
        printf("La liste est vide\n");
        return;
    }
    printf("Date\tIP\tNiveau\tMessage\n");
    while (liste != NULL) {
        printf("%s\t%s\t%s\t%s\n", liste->donnee.date, liste->donnee.ip, liste->donnee.niveau, liste->donnee.message);
        liste = liste->suivant;
    }
}
