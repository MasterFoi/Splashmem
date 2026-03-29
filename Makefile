# Nom de l'exécutable final
TARGET = splash

# Options de compilation
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 $(shell pkg-config --cflags sdl3)
LDFLAGS = $(shell pkg-config --libs sdl3) -ldl

# Liste des fichiers objets pour le moteur principal
OBJS = main.o game.o render.o

# Liste de tous les bots (bibliothèques dynamiques)
BOTS = bot_example.so bot_test.so bot_scanner.so bot_spiral.so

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

bot_example.so: bot_example.c actions.h
	$(CC) $(CFLAGS) -fPIC -shared bot_example.c -o bot_example.so

bot_test.so: bot_test.c actions.h
	$(CC) $(CFLAGS) -fPIC -shared bot_test.c -o bot_test.so

bot_scanner.so: bot_scanner.c actions.h
	$(CC) $(CFLAGS) -fPIC -shared bot_scanner.c -o bot_scanner.so

bot_spiral.so: bot_spiral.c actions.h
	$(CC) $(CFLAGS) -fPIC -shared bot_spiral.c -o bot_spiral.so

# Nettoyage des fichiers temporaires
clean:
	rm -f *.o $(TARGET) *.so

.PHONY: all clean