#include <GL/freeglut.h>
#include <time.h>

// --- AJOUT POUR LA MUSIQUE ---
#include <windows.h>
#include <mmsystem.h>
// -----------------------------

#include "include/config.h"
#include "include/graphics.h"
#include "include/input.h"
#include "include/game.h"
#include "include/snake.h"
#include "include/creatures.h"

int main(int argc, char** argv)
{
    srand(time(NULL));

    initSnake();
    newFood();
    initCreatures();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(720, 720);
    glutCreateWindow("Snake : Evolution Realm");

    // --- MUSIQUE DE FOND ---
    // 1. Ouvre le fichier MP3 et lui donne le nom "bgm"
    mciSendString("open \"music.mp3\" type mpegvideo alias bgm", NULL, 0, NULL);
    // 2. Joue "bgm" en boucle (repeat)
    mciSendString("play bgm repeat", NULL, 0, NULL);
    // -----------------------

    // --- IMPORTANT : Charger les textures après la création de la fenêtre ---
    initTextures(); 
    // ----------------------------------------------------------------------

    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(speed, timer, 0);

    glutMainLoop();
    
    // Nettoyage (ne sera atteint que si glutMainLoop se termine, ce qui est rare, mais c'est propre)
    freeSnake();
    mciSendString("close bgm", NULL, 0, NULL);

    return 0;
}