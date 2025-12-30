#include <stdlib.h>
#include <GL/freeglut.h>
#include <windows.h>
#include <mmsystem.h>
#include "include/graphics.h"
#include "include/config.h"
#include "include/game.h"
#include "include/snake.h"
#include "include/creatures.h"

// Variables
static int cx[MAX_CREATURES], cy[MAX_CREATURES];
static int creatureType[MAX_CREATURES];
static int creatureCount = 6;

void initCreatures(void)
{
    int i;
    creatureCount = 4 + stage;
    if (creatureCount > MAX_CREATURES)
        creatureCount = MAX_CREATURES;

    for (i = 0; i < creatureCount; i++) {
        int validPosition = 0;
        
        // --- BOUCLE DE SÉCURITÉ ---
        // On cherche une position tant qu'on tombe sur le serpent
        while (!validPosition) {
            cx[i] = rand() % GRID;
            cy[i] = rand() % (GRID - 2); // Pas dans le HUD
            
            // Si la case est libre (pas de serpent), on valide
            if (!isSnakeAt(cx[i], cy[i])) {
                validPosition = 1;
            }
        }
        // --------------------------

        creatureType[i] = rand() % 2;
    }
}

void moveCreatures(void)
{
    int i;
    for (i = 0; i < creatureCount; i++) {
        if (creatureType[i] == 0) {
            if (rand() % 5 == 0) {
                cx[i] += (rand() % 3) - 1;
                cy[i] += (rand() % 3) - 1;
            }
        } else {
            if (rand() % 4 == 0 && snakeHead != NULL) {
                if (cx[i] < snakeHead->x) cx[i]++;
                if (cx[i] > snakeHead->x) cx[i]--;
                if (cy[i] < snakeHead->y) cy[i]++;
                if (cy[i] > snakeHead->y) cy[i]--;
            }
        }

        // Limites de la grille
        if (cx[i] < 0) cx[i] = 0;
        if (cy[i] < 0) cy[i] = 0;
        if (cx[i] >= GRID) cx[i] = GRID - 1;
        
        // Empêcher l'ennemi de monter dans la barre de score
        if (cy[i] >= (GRID - 2)) cy[i] = (GRID - 3);

        // Collision immédiate (Si l'ennemi marche sur la TÊTE du serpent)
        if (snakeHead != NULL) {
            if (cx[i] == snakeHead->x && cy[i] == snakeHead->y) {
                PlaySound("dead.wav", NULL, SND_ASYNC | SND_FILENAME);
                gameState = GAMEOVER;
            }
        }
    }
}

int hitCreature(int x, int y)
{
    int i;
    for (i = 0; i < creatureCount; i++)
        if (cx[i] == x && cy[i] == y)
            return 1;
    return 0;
}

void drawCreatures(void)
{
    int i;
    for (i = 0; i < creatureCount; i++) {
        if (creatureType[i] == 0)
            glColor3f(0.8f, 0.8f, 0.3f);
        else
            glColor3f(0.8f, 0.3f, 0.3f);
        drawCell(cx[i], cy[i]);
    }
}