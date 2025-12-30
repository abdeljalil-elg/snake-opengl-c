#include <GL/freeglut.h>
#include <GL/glu.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

#include "include/graphics.h"
#include "include/config.h"
#include "include/game.h"
#include "include/snake.h"
#include "include/creatures.h"

#define PI 3.14159265358979323846

// Définition manuelle pour la compatibilité Windows
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

// ID de la texture de fond
GLuint menuBgTexID;

/* --- CHARGEMENT TEXTURE --- */
GLuint loadTexture(const char* filename) {
    GLuint textureID = 0;
    int width, height, nrChannels;
    
    // Chargement de l'image
    unsigned char *data = stbi_load(filename, &width, &height, &nrChannels, 0);
    
    if (data) {
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);

        // Paramètres pour éviter les bordures blanches et lisser l'image
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Détection automatique du format (RGB ou RGBA)
        int format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        
        stbi_image_free(data);
        printf("Succes : Texture '%s' chargee.\n", filename);
    } else {
        printf("ERREUR : Impossible de charger '%s'. Verifiez le nom du fichier !\n", filename);
    }
    return textureID;
}

void initTextures(void) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // On charge uniquement l'image de fond (avec les boutons déjà dessinés dessus)
    menuBgTexID = loadTexture("menu.jpg");
}

/* --- OUTILS DE DESSIN --- */
float toGL(int c) { return -1.0f + 2.0f * c / GRID; }

void drawCircle(float x, float y, float radius, float r, float g, float b) {
    glColor3f(r, g, b); glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 30) { float rad = i*PI/180; glVertex2f(x+cos(rad)*radius, y+sin(rad)*radius); } glEnd();
}
void drawRect(int x, int y, float r, float g, float b) {
    float s = 2.0f/GRID; float x1=toGL(x), y1=toGL(y); glColor3f(r,g,b);
    glBegin(GL_QUADS); glVertex2f(x1,y1); glVertex2f(x1+s,y1); glVertex2f(x1+s,y1+s); glVertex2f(x1,y1+s); glEnd();
}
void drawCell(int x, int y) { drawRect(x,y,1,1,1); }
void drawText(float x, float y, const char* t, void* font) {
    glRasterPos2f(x, y); for (int i = 0; t[i]; i++) glutBitmapCharacter(font, t[i]);
}

/* --- AFFICHER LE FOND --- */
void drawBackgroundTexture(GLuint textureID) {
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, textureID); glColor3f(1,1,1);
    glBegin(GL_QUADS);
        glTexCoord2f(0,1); glVertex2f(-1,-1); glTexCoord2f(1,1); glVertex2f(1,-1);
        glTexCoord2f(1,0); glVertex2f(1,1);  glTexCoord2f(0,0); glVertex2f(-1,1);
    glEnd(); glDisable(GL_TEXTURE_2D);
}

/* --- MENU PRINCIPAL --- */
void drawMenuSelector(void) {
    float cursorY = 0.0f;
    
    // --- POSITIONS ALIGNÉES (Basées sur vos tests) ---
    if (menuSelector == 0) cursorY =  0.01f;  // PLAY
    if (menuSelector == 1) cursorY = -0.2f;  // OPTIONS
    if (menuSelector == 2) cursorY = -0.425f;  // LEADERBOARD
    if (menuSelector == 3) cursorY = -0.65f;  // QUIT
    // ------------------------------------------------

    // Animation Clignotement
    float t = glutGet(GLUT_ELAPSED_TIME)/200.0f;
    glColor3f(0.2f+0.8f*((sin(t)+1)/2), 1, 0.2f);
    
    // Dessin du triangle (Flèche)
    float cx = -0.35f; 
    float sz = 0.04f; 
    glBegin(GL_TRIANGLES); 
        glVertex2f(cx, cursorY); 
        glVertex2f(cx-sz, cursorY+sz/2); 
        glVertex2f(cx-sz, cursorY-sz/2); 
    glEnd();
}

void drawMenu(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    // 1. Fond
    drawBackgroundTexture(menuBgTexID);
    // 2. Curseur
    drawMenuSelector();
}

/* --- ECRANS SECONDAIRES --- */
void drawOptionsScreen(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    drawBackgroundTexture(menuBgTexID);

    glColor3f(1,1,1);
    drawText(-0.15f, 0.4f, "OPTIONS", GLUT_BITMAP_TIMES_ROMAN_24);

    char buf[64];
    // Option Difficulté
    if (optionSelector == 0) glColor3f(0.2f, 1.0f, 0.2f); else glColor3f(0.8f, 0.8f, 0.8f);
    char* diffText = "NORMAL";
    if (difficultyLevel == 0) diffText = "EASY";
    if (difficultyLevel == 2) diffText = "HARD";
    sprintf(buf, "DIFFICULTY : < %s >", diffText);
    drawText(-0.3f, 0.1f, buf, GLUT_BITMAP_HELVETICA_18);

    // Option Musique
    if (optionSelector == 1) glColor3f(0.2f, 1.0f, 0.2f); else glColor3f(0.8f, 0.8f, 0.8f);
    sprintf(buf, "MUSIC : < %s >", musicEnabled ? "ON" : "OFF");
    drawText(-0.3f, -0.1f, buf, GLUT_BITMAP_HELVETICA_18);

    glColor3f(1,1,1);
    drawText(-0.45f, -0.5f, "ARROWS to Change | ENTER to Return", GLUT_BITMAP_HELVETICA_18);
}

void drawLeaderboardScreen(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    drawBackgroundTexture(menuBgTexID);

    glColor3f(1,1,1);
    drawText(-0.25f, 0.4f, "TOP 5 SCORES", GLUT_BITMAP_TIMES_ROMAN_24);

    char buf[64];
    float yPos = 0.15f;
    for(int i=0; i<5; i++) {
        sprintf(buf, "%d. %s  -  %d", i+1, topScores[i].name, topScores[i].score);
        drawText(-0.2f, yPos, buf, GLUT_BITMAP_HELVETICA_18);
        yPos -= 0.15f;
    }
    
    glColor3f(0.8f, 0.8f, 0.8f);
    drawText(-0.35f, -0.6f, "Press [ENTER] to Return", GLUT_BITMAP_HELVETICA_18);
}

/* --- JEU --- */
void drawHUD(void) {
    glColor3f(0.05f, 0.05f, 0.1f); glBegin(GL_QUADS); glVertex2f(-1,1); glVertex2f(1,1); glVertex2f(1,0.88f); glVertex2f(-1,0.88f); glEnd();
    glColor3f(0.0f, 0.8f, 0.4f); glLineWidth(2.0f); glBegin(GL_LINES); glVertex2f(-1,0.88f); glVertex2f(1,0.88f); glEnd();
    char buf[64]; sprintf(buf, "STAGE: %d     |     SCORE: %d", stage, (snakeLen - 7) * 10);
    glColor3f(1.0f, 1.0f, 1.0f); drawText(-0.35f, 0.92f, buf, GLUT_BITMAP_HELVETICA_18);
}

void drawRegions(void) {
    for (int x = 0; x < GRID; x++) for (int y = 0; y < GRID; y++) {
        if ((x+y)%2 == 0) drawRect(x, y, 0.05f, 0.05f, 0.07f); else drawRect(x, y, 0.04f, 0.04f, 0.06f);
    }
}
void drawFoodGL(void) {
    float s = 2.0f / GRID; float cx = toGL(foodX) + s/2; float cy = toGL(foodY) + s/2;
    float t = glutGet(GLUT_ELAPSED_TIME) / 200.0f; float pulse = (sin(t) + 3.0f) / 4.0f;
    drawCircle(cx, cy, (s/2.2)*pulse, 1.0f, 0.2f, 0.2f);
}

// --- FONCTION CORRIGÉE POUR LE BUG DE LA TRAINÉE VERTE ---
void drawSnakeGL(void) {
    SnakeNode* current = snakeHead; 
    SnakeNode* prev = NULL; 
    float s = 2.0f / GRID; 
    float br = s * 0.45f;

    while(current != NULL) {
        float cx = toGL(current->x) + s/2; 
        float cy = toGL(current->y) + s/2;

        if (prev != NULL) {
            // CORRECTION ICI : On vérifie la distance
            int dx = abs(prev->x - current->x);
            int dy = abs(prev->y - current->y);

            // Si la distance est <= 1 case, on dessine la ligne. Sinon (téléportation), on ne dessine pas.
            if (dx <= 1 && dy <= 1) {
                float px = toGL(prev->x) + s/2; 
                float py = toGL(prev->y) + s/2;
                
                glColor3f(0.0f, 0.8f, 0.2f); 
                glBegin(GL_QUADS);
                if (fabs(px-cx) > fabs(py-cy)) { 
                    glVertex2f(px, py-br); glVertex2f(cx, cy-br); 
                    glVertex2f(cx, cy+br); glVertex2f(px, py+br); 
                } 
                else { 
                    glVertex2f(px-br, py); glVertex2f(cx-br, cy); 
                    glVertex2f(cx+br, cy); glVertex2f(px+br, py); 
                }
                glEnd();
            }
        }
        
        // On dessine toujours la tête et les noeuds
        if (prev == NULL) { 
            drawCircle(cx, cy, br*1.1, 0.2f, 1.0f, 0.4f); 
            glColor3f(0,0,0); glPointSize(4.0f); 
            glBegin(GL_POINTS); glVertex2f(cx, cy); glEnd(); 
        } else { 
            drawCircle(cx, cy, br, 0.0f, 0.8f, 0.2f); 
        }
        
        prev = current; 
        current = current->next;
    }
}

void drawGameOver(void) {
    glClearColor(0.1f, 0.0f, 0.0f, 1.0f); glClear(GL_COLOR_BUFFER_BIT);
    // Fond teinté rouge
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, menuBgTexID); 
    glColor3f(0.6f, 0.1f, 0.1f); 
    glBegin(GL_QUADS); glTexCoord2f(0, 1); glVertex2f(-1, -1); glTexCoord2f(1, 1); glVertex2f( 1, -1); glTexCoord2f(1, 0); glVertex2f( 1,  1); glTexCoord2f(0, 0); glVertex2f(-1,  1); glEnd();
    glDisable(GL_TEXTURE_2D);
    
    checkNewScore((snakeLen - 7) * 10);
    
    glColor3f(1,1,1);
    drawText(-0.25f, 0.2f, "GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24);
    char sBuf[32]; sprintf(sBuf, "SCORE: %d", (snakeLen-7)*10);
    drawText(-0.15f, 0.0f, sBuf, GLUT_BITMAP_HELVETICA_18);
    drawText(-0.35f, -0.3f, "PRESS [R] TO RESTART", GLUT_BITMAP_HELVETICA_18);
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    if (gameState == MENU) { drawMenu(); glFlush(); return; }
    if (gameState == OPTIONS) { drawOptionsScreen(); glFlush(); return; }
    if (gameState == LEADERBOARD) { drawLeaderboardScreen(); glFlush(); return; }
    if (gameState == GAMEOVER) { drawGameOver(); glFlush(); return; }

    drawRegions();
    drawFoodGL();
    extern void drawCreatures(void); drawCreatures(); 
    drawSnakeGL();   
    drawHUD();

    glFlush();
}