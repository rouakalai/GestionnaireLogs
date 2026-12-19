#include <stdio.h>
#include <stdlib.h>
#include "log.h"
#include "menu.h"

int main(void) {
    Maillon *liste = NULL;

    afficherMenuPrincipal(&liste);

    libererListe(liste);
    printf("Memoire liberee. Fin du programme.\n");
    return 0;
}