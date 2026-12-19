#include "log.h"
#include <stdio.h>

int main() {
    Maillon* liste = NULL;

    // Ajout de logs
    Log log1 = {"2026-11-18 10:42:15", "192.168.1.10", "ERROR", "Echec de connexion SSH"};
    ajouterLog(&liste, log1);

    Log log2 = {"2026-11-18 10:43:15", "192.168.1.11", "INFO", "Connexion réussie"};
    ajouterLog(&liste, log2);

    // Affichage des logs
    printf("Liste des logs:\n");
    afficherListe(liste);

    // Libération de la liste
    libererListe(liste);

    return 0;
}
