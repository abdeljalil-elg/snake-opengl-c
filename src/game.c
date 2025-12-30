#include <GL/freeglut.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <mmsystem.h>

#include "include/config.h"
#include "include/game.h"
#include "include/snake.h"
#include "include/creatures.h"

int gameState = MENU;
int direction = RIGHT;
int stage = 1;
int speed = 150; // Vitesse par défaut (Normal)
int menuSelector = 0;

// --- NOUVELLES VARIABLES ---
int optionSelector = 0;
int difficultyLevel = 1; // Par défaut Normal
int musicEnabled = 1;    // Par défaut ON
HighScore topScores[5];  // Liste des scores en mémoire

// Initialisation des scores (si le fichier n'existe pas)
void initDefaultScores(void) {
    sprintf(topScores[0].name, "MASTER"); topScores[0].score = 500;
    sprintf(topScores[1].name, "SNAKE");  topScores[1].score = 300;
    sprintf(topScores[2].name, "PLAYER"); topScores[2].score = 100;
    sprintf(topScores[3].name, "NOOB");   topScores[3].score = 50;
    sprintf(topScores[4].name, "EMPTY");  topScores[4].score = 0;
}

// Charger les scores depuis scores.txt
void loadHighScores(void) {
    FILE *f = fopen("scores.txt", "rb");
    if (f == NULL) {
        initDefaultScores();
        saveHighScores(); // Créer le fichier pour la prochaine fois
    } else {
        fread(topScores, sizeof(HighScore), 5, f);
        fclose(f);
    }
}

// Sauvegarder les scores dans scores.txt
void saveHighScores(void) {
    FILE *f = fopen("scores.txt", "wb");
    if (f != NULL) {
        fwrite(topScores, sizeof(HighScore), 5, f);
        fclose(f);
    }
}

// Vérifier et insérer un nouveau score après Game Over
void checkNewScore(int finalScore) {
    int i, j;
    for (i = 0; i < 5; i++) {
        if (finalScore > topScores[i].score) {
            // Décaler les scores inférieurs vers le bas
            for (j = 4; j > i; j--) {
                topScores[j] = topScores[j-1];
            }
            // Insérer le nouveau
            topScores[i].score = finalScore;
            sprintf(topScores[i].name, "YOU"); // Nom générique
            saveHighScores();
            break;
        }
    }
}

// Appliquer la musique ON/OFF
void updateMusicState(void) {
    if (musicEnabled) {
        mciSendString("play bgm repeat", NULL, 0, NULL);
    } else {
        mciSendString("pause bgm", NULL, 0, NULL);
    }
}

void resetGame(void){
    gameState = PLAY;
    direction = RIGHT;
    stage = 1;
    menuSelector = 0;

    // Appliquer la difficulté choisie
    if (difficultyLevel == 0) speed = 200; // Easy (Lent)
    if (difficultyLevel == 1) speed = 140; // Normal
    if (difficultyLevel == 2) speed = 80;  // Hard (Rapide)

    initSnake();
    newFood();
    initCreatures();
}

void timer(int v){
    if (gameState == PLAY) {
        moveSnake();
        moveCreatures();
    }
    glutPostRedisplay();
    glutTimerFunc(speed, timer, 0);
}