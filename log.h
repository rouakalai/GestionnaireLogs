#ifndef LOG_H
#define LOG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IP_LENGTH 16
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char date[20];
    char ip[MAX_IP_LENGTH];
    char niveau[10];
    char message[MAX_MESSAGE_LENGTH];
} Log;

typedef struct Maillon {
    Log donnee;
    struct Maillon *suivant;
} Maillon;

typedef struct {
    char ip[16];
    int nb_echecs;
} StatIP;

#ifdef __cplusplus
extern "C" {
#endif

Maillon* creerMaillon(Log log);
void libererListe(Maillon* liste);
void ajouterLog(Maillon** liste, Log log);
void afficherListe(Maillon* liste);

#ifdef __cplusplus
}
#endif

#endif // LOG_H
