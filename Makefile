# Makefile pour le Gestionnaire de Logs de Securite
# Compilation avec GCC

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic

# Liste des fichiers sources (sans les tests)
SRCS = main.c log.c saisie.c fichier.c recherche.c tri.c analyse.c rapport.c menu.c

# Liste des fichiers objets correspondants
OBJS = $(SRCS:.c=.o)

# Nom de l'executable
TARGET = GestionnaireLogs.exe

# Regle par defaut : tout compiler
all: $(TARGET)

# Edition des liens pour creer l'executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -mconsole

# Compilation de chaque fichier .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des fichiers objets et de l'executable
clean:
	del *.o $(TARGET)

.PHONY: all clean