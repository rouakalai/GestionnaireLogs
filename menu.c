#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "saisie.h"
#include "fichier.h"
#include "recherche.h"
#include "tri.h"
#include "analyse.h"
#include "rapport.h"

/* Demande un nom de fichier et enleve le '\n' */
void lireNomFichier(char *nom, char *question) {
    int n;
    printf("%s", question);
    if (fgets(nom, 100, stdin) == NULL) {
        nom[0] = '\0';
        return;
    }
    n = strlen(nom);
    if (n > 0 && nom[n - 1] == '\n') nom[n - 1] = '\0';
}

void afficherMenuPrincipal(Maillon **liste) {
    int choix, sousChoix;
    char nomFichier[100];
    Log nouveauLog;

    do {
        printf("\n=== GESTIONNAIRE DE LOGS DE SECURITE ===\n");
        printf("1. Charger un fichier de logs\n");
        printf("2. Afficher tous les logs\n");
        printf("3. Ajouter un log\n");
        printf("4. Rechercher des logs\n");
        printf("5. Trier les logs\n");
        printf("6. Statistiques\n");
        printf("7. Detecter les IP suspectes\n");
        printf("8. Exporter le rapport d'alertes\n");
        printf("9. Sauvegarder les logs\n");
        printf("10. Quitter\n");
        choix = saisirMenu(1, 10, "Votre choix : ");

        if (choix == 1) {
            lireNomFichier(nomFichier, "Nom du fichier a charger : ");
            libererListe(*liste);
            *liste = NULL;
            chargerFichier(nomFichier, liste);
        }
        if (choix == 2) {
            afficherListe(*liste);
        }
        if (choix == 3) {
            saisirLogComplet(&nouveauLog);
            ajouterLog(liste, nouveauLog);
            printf("Log ajoute avec succes.\n");
        }
        if (choix == 4) {
            sousChoix = saisirMenu(1, 4,
                "1. Par adresse IP\n2. Par niveau\n3. Par mot-cle\n4. Par plage de dates\nVotre choix : ");
            if (sousChoix == 1) rechercherParIP(*liste);
            if (sousChoix == 2) rechercherParNiveau(*liste);
            if (sousChoix == 3) rechercherParMotCle(*liste);
            if (sousChoix == 4) rechercherParDateRange(*liste);
        }
        if (choix == 5) {
            sousChoix = saisirMenu(1, 3,
                "1. Par date\n2. Par adresse IP\n3. Par niveau\nVotre choix : ");
            if (sousChoix == 1) trierParDate(*liste);
            if (sousChoix == 2) trierParIP(*liste);
            if (sousChoix == 3) trierParNiveau(*liste);
            printf("Liste triee.\n");
        }
        if (choix == 6) {
            analyserStats(*liste);
        }
        if (choix == 7) {
            detecterIPsSuspectes(*liste);
        }
        if (choix == 8) {
            lireNomFichier(nomFichier, "Nom du fichier de rapport : ");
            exporterRapportAlertes(*liste, nomFichier);
        }
        if (choix == 9) {
            lireNomFichier(nomFichier, "Nom du fichier de sauvegarde : ");
            sauvegarderFichier(nomFichier, *liste);
        }
    } while (choix != 10);

    printf("Au revoir.\n");
}