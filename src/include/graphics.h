#ifndef GRAPHICS_H
#define GRAPHICS_H

// Conversion grille -> OpenGL
float toGL(int c);

// Fonctions de dessin
void drawCircle(float x, float y, float radius, float r, float g, float b);
void drawRect(int x, int y, float r, float g, float b);
void drawCell(int x, int y); 

void drawText(float x, float y, const char* t, void* font);

// --- GESTION DES TEXTURES ---
void initTextures(void);

void drawRegions(void);
void display(void);

#endif