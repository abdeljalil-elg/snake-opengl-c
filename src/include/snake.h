#ifndef SNAKE_H
#define SNAKE_H

typedef struct SnakeNode {
    int x, y;
    struct SnakeNode* next;
} SnakeNode;

extern SnakeNode* snakeHead;
extern int snakeLen;
extern int foodX, foodY;

void initSnake(void);
void moveSnake(void);
void newFood(void);
void drawFood(void);
void freeSnake(void);
int checkSelfCollision(int x, int y);


int isSnakeAt(int x, int y);


#endif