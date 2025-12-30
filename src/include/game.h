#ifndef GAME_H
#define GAME_H

// --- NOUVEAU : Structure pour les scores ---
typedef struct {
    char name[20];
    int score;
} HighScore;

// Variables globales
extern int gameState;
extern int direction;
extern int stage;
extern int speed;
extern int menuSelector; 

// --- Variables pour les options et leaderboard ---
extern int optionSelector; // Pour naviguer dans le menu options
extern int difficultyLevel; // 0=Easy, 1=Normal, 2=Hard
extern int musicEnabled;    // 1=ON, 0=OFF
extern HighScore topScores[5]; // Tableau des 5 meilleurs scores

// Fonctions
void resetGame(void);
void timer(int v);
void loadHighScores(void);
void saveHighScores(void);
void checkNewScore(int score);
void updateMusicState(void);

#endif