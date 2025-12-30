#include <stdlib.h>
#include <stdio.h>
#include <windows.h>
#include <mmsystem.h>
#include "include/snake.h"
#include "include/config.h"
#include "include/game.h"
#include "include/creatures.h"
#include "include/graphics.h"
#include <GL/freeglut.h>

SnakeNode* snakeHead = NULL;
int snakeLen = 0;
int foodX, foodY;

void freeSnake(void) {
    SnakeNode* current = snakeHead;
    SnakeNode* nextNode;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    snakeHead = NULL;
    snakeLen = 0;
}

void initSnake(void) {
    freeSnake();
    snakeLen = 7;
    int startX = GRID / 2;
    int startY = GRID / 2;

    snakeHead = (SnakeNode*)malloc(sizeof(SnakeNode));
    snakeHead->x = startX;
    snakeHead->y = startY;
    snakeHead->next = NULL;

    SnakeNode* current = snakeHead;
    for (int i = 1; i < snakeLen; i++) {
        SnakeNode* newNode = (SnakeNode*)malloc(sizeof(SnakeNode));
        newNode->x = startX - i;
        newNode->y = startY;
        newNode->next = NULL;
        current->next = newNode;
        current = newNode;
    }
}

// --- NOUVELLE FONCTION DE VERIFICATION ---
int isSnakeAt(int x, int y) {
    SnakeNode* current = snakeHead;
    while (current != NULL) {
        if (current->x == x && current->y == y) {
            return 1; // Le serpent est ici
        }
        current = current->next;
    }
    return 0; // Le serpent n'est pas ici
}
// -----------------------------------------

int region(int x) {
    if (x < GRID / 3) return 0;
    if (x < 2 * GRID / 3) return 1;
    return 2;
}

void newFood(void) {
    int valid = 0;
    while (!valid) {
        valid = 1;
        foodX = rand() % GRID;
        // La pomme ne doit pas apparaître dans les 2 lignes du haut (HUD)
        foodY = rand() % (GRID - 2); 
        
        // On vérifie que la pomme n'est pas sur le serpent
        if (isSnakeAt(foodX, foodY)) {
            valid = 0;
        }
    }
}

void drawFood(void) {
    glColor3f(1.0f, 0.2f, 0.2f);
    drawCell(foodX, foodY);
}

int checkSelfCollision(int x, int y) {
    if (snakeHead == NULL || snakeHead->next == NULL) return 0;
    SnakeNode* current = snakeHead->next; 
    while (current != NULL) {
        if (current->x == x && current->y == y) return 1;
        current = current->next;
    }
    return 0;
}

void moveSnake(void) {
    int newX = snakeHead->x;
    int newY = snakeHead->y;

    if (direction == RIGHT) newX++;
    if (direction == LEFT)  newX--;
    if (direction == UP)    newY++;
    if (direction == DOWN)  newY--;

    // --- TRAVERSÉE DES MURS (WRAP-AROUND) ---
    // 1. Gestion Horizontale
    if (newX < 0) newX = GRID - 1;
    else if (newX >= GRID) newX = 0;

    // 2. Gestion Verticale (Avec limite HUD)
    if (newY < 0) newY = (GRID - 3);
    else if (newY >= (GRID - 2)) newY = 0;
    // ----------------------------------------

    // 3. MORT (Collision Soi-même)
    int r = region(newX);
    if (r != 2) {
        if (checkSelfCollision(newX, newY)) {
            PlaySound("dead.wav", NULL, SND_ASYNC | SND_FILENAME);
            gameState = GAMEOVER;
            return;
        }
    }

    // 4. MORT (Collision Créature)
    if (hitCreature(newX, newY)) {
        PlaySound("dead.wav", NULL, SND_ASYNC | SND_FILENAME);
        gameState = GAMEOVER;
        return;
    }

    SnakeNode* newHead = (SnakeNode*)malloc(sizeof(SnakeNode));
    newHead->x = newX;
    newHead->y = newY;
    newHead->next = snakeHead;
    snakeHead = newHead;

    // 5. MANGER
    if (newX == foodX && newY == foodY) {
        PlaySound("eat.wav", NULL, SND_ASYNC | SND_FILENAME);
        snakeLen++;
        if (snakeLen % 6 == 0) {
            stage++;
            speed -= 15;
            if (speed < 90) speed = 90;
            initCreatures(); // Réinitialise les ennemis proprement
        }
        newFood();
    } else {
        SnakeNode* current = snakeHead;
        while (current->next != NULL && current->next->next != NULL) {
            current = current->next;
        }
        free(current->next);
        current->next = NULL;
    }
}