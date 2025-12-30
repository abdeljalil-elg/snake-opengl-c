# Compilateur
CC = gcc

# Options : -Iinclude permet de trouver les .h dans le dossier include
CFLAGS = -Wall -std=c99 -Iinclude

# Bibliothèques pour Windows (FreeGLUT + OpenGL + WinMM pour le son/temps)
LDFLAGS = -lfreeglut -lopengl32 -lglu32 -lwinmm -lm

# Liste explicite de tes fichiers sources
SRCS = src/main.c \
       src/game.c \
       src/snake.c \
       src/creatures.c \
       src/graphics.c \
       src/input.c

# Conversion automatique des .c en .o
OBJS = $(SRCS:.c=.o)

# Nom de l'exécutable
EXEC = snake.exe

# Règle principale
all: $(EXEC)

# Création de l'exécutable
$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $(EXEC) $(LDFLAGS)

# Compilation des fichiers objets
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage (Commande Windows 'del')
clean:
	del /Q src\*.o $(EXEC)