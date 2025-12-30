#include <GL/freeglut.h>
#include <stdlib.h>
#include <windows.h> 
#include <mmsystem.h>

#include "include/config.h"
#include "include/game.h"
#include "include/snake.h"
#include "include/input.h"

void keyboard(unsigned char key, int x, int y)
{
    switch (key) {
        case 13: // ENTRÉE
            if (gameState == MENU) {
                if (menuSelector == 0) { // PLAY
                    resetGame();
                }
                else if (menuSelector == 1) { // OPTIONS
                    gameState = OPTIONS;
                    optionSelector = 0;
                }
                else if (menuSelector == 2) { // LEADERBOARD
                    loadHighScores(); // Recharger les scores frais
                    gameState = LEADERBOARD;
                }
                else if (menuSelector == 3) { // QUIT
                    freeSnake();
                    mciSendString("close bgm", NULL, 0, NULL);
                    exit(0);
                }
            }
            // Retour au menu depuis les sous-écrans
            else if (gameState == OPTIONS || gameState == LEADERBOARD) {
                gameState = MENU;
            }
            else if (gameState == GAMEOVER) {
                // Sauvegarder le score si ce n'est pas déjà fait
                // (Note : on le fait généralement au moment du crash, mais ici c'est safe)
                gameState = MENU;
            }
            break;

        case 27: // ECHAP
        case 'b':
        case 'B':
            if (gameState == OPTIONS || gameState == LEADERBOARD) gameState = MENU;
            else if (gameState == PLAY) gameState = PAUSE;
            else if (gameState == PAUSE) gameState = PLAY;
            break;

        case 'p': if (gameState == PLAY) gameState = PAUSE; else if (gameState == PAUSE) gameState = PLAY; break;
        case 'r': if (gameState == GAMEOVER) resetGame(); break;
    }
}

void specialKeys(int key, int x, int y)
{
    // --- MENU PRINCIPAL ---
    if (gameState == MENU) {
        if (key == GLUT_KEY_UP) {
            menuSelector--; if (menuSelector < 0) menuSelector = 3;
        }
        if (key == GLUT_KEY_DOWN) {
            menuSelector++; if (menuSelector > 3) menuSelector = 0;
        }
    }
    // --- MENU OPTIONS (Navigation + Modification) ---
    else if (gameState == OPTIONS) {
        if (key == GLUT_KEY_UP || key == GLUT_KEY_DOWN) {
            // Changer de ligne (Difficulté <-> Musique)
            optionSelector = !optionSelector; 
        }
        
        if (key == GLUT_KEY_LEFT || key == GLUT_KEY_RIGHT) {
            // Modifier la valeur
            if (optionSelector == 0) { // DIFFICULTÉ
                if (key == GLUT_KEY_RIGHT) difficultyLevel++;
                else difficultyLevel--;
                
                // Garder entre 0 et 2
                if (difficultyLevel > 2) difficultyLevel = 0;
                if (difficultyLevel < 0) difficultyLevel = 2;
            }
            else if (optionSelector == 1) { // MUSIQUE
                musicEnabled = !musicEnabled; // Toggle 0 ou 1
                updateMusicState(); // Appliquer immédiatement
            }
        }
    }
    // --- JEU ---
    else if (gameState == PLAY) {
        switch (key) {
            case GLUT_KEY_UP:    if (direction != DOWN) direction = UP; break;
            case GLUT_KEY_DOWN:  if (direction != UP)   direction = DOWN; break;
            case GLUT_KEY_LEFT:  if (direction != RIGHT) direction = LEFT; break;
            case GLUT_KEY_RIGHT: if (direction != LEFT)  direction = RIGHT; break;
        }
    }
}