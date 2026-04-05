# Nom de l'exécutable final
TARGET = splash

# Options de compilation
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 $(shell pkg-config --cflags sdl3)
LDFLAGS = $(shell pkg-config --libs sdl3) -ldl

# Liste des fichiers objets pour le moteur principal
OBJS = main.o game.o render.o

# Liste de tous les bots (bibliothèques dynamiques)
BOTS = p1.so p2.so p3.so p4.so

# Règle par défaut : compile le jeu et tous les bots
all: $(TARGET) $(BOTS)

# Liaison de l'exécutable 'splash'
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compilation des modules individuels du moteur
main.o: main.c actions.h game_structs.h
	$(CC) $(CFLAGS) -c main.c

game.o: game.c actions.h game_structs.h
	$(CC) $(CFLAGS) -c game.c

render.o: render.c game_structs.h
	$(CC) $(CFLAGS) -c render.c

# --- Compilation des Bots (Bibliothèques dynamiques .so) ---

p1.so: p1.c actions.h
	$(CC) $(CFLAGS) -fPIC -shared p1.c -o p1.so

p2.so: p2.c actions.h
	$(CC) $(CFLAGS) -fPIC -shared p2.c -o p2.so

p3.so: p3.c actions.h
	$(CC) $(CFLAGS) -fPIC -shared p3.c -o p3.so

p4.so: p4.c actions.h
	$(CC) $(CFLAGS) -fPIC -shared p4.c -o p4.so

# Nettoyage des fichiers temporaires
clean:
	rm -f *.o $(TARGET) *.so

.PHONY: all clean