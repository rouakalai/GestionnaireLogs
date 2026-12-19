#ifndef FICHIER_H
#define FICHIER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "log.h"

int chargerFichier(const char *nomFichier, Maillon **liste);
int sauvegarderFichier(const char *nomFichier, Maillon *liste);

#endif