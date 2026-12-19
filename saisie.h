#ifndef SAISIE_H
#define SAISIE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "log.h"

void saisirIPv4(char *ipv4);
void saisirDateEtHeure(char *dateEtHeure);
void saisirNiveauLog(char *niveauLog);
void saisirMessage(char *message);
int saisirMenu(int min, int max, const char *menu);
int saisirLogComplet(Log *log);

#endif
