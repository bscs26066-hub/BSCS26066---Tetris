#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;


const int ROWS = 20;
const int COLS = 10;
const int CELL = 25;

const int BOARD_X = 25;
const int BOARD_Y = 70;


int board[ROWS][COLS];


const int colors[8][3] = {
    {20,20,30},
    {0,220,220},
    {240,220,0},
    {170,0,220},
    {0,220,0},
    {220,0,0},
    {0,80,220},
    {240,130,0}
};

int blockX = 3;
int blockY = 0;
int blockType = 1;


int block[4][4] = {
    {0, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 0, 0}
};
int fallCounter = 0;


void drawRect(int x, int y, int w, int h,
              int r, int g, int b) {

    int py = y;

    while (py < y + h) {

        int px = x;

        while (px < x + w) {

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H) {

                img.pic[py][px][0] = r;
                img.pic[py][px][1] = g;
                img.pic[py][px][2] = b;
            }

            px++;
        }

        py++;
    }
}


void drawCell(int row, int col, int color) {

    int x = BOARD_X + col * CELL;
    int y = BOARD_Y + row * CELL;

    drawRect(x + 1, y + 1,
             CELL - 2, CELL - 2,
             colors[color][0],
             colors[color][1],
             colors[color][2]);
}


void clearScreen() {

    int y = 0;

    while (y < img.H) {

        int x = 0;

        while (x < img.W) {

            img.pic[y][x][0] = 20;
            img.pic[y][x][1] = 20;
            img.pic[y][x][2] = 30;

            x++;
        }

        y++;
    }
}


void initializeBoard() {

    int row = 0;

    while (row < ROWS) {

        int col = 0;

        while (col < COLS) {

            board[row][col] = 0;

            col++;
        }

        row++;
    }
}


void drawBoard() {

    int row = 0;

    while (row < ROWS) {

        int col = 0;

        while (col < COLS) {

            if (board[row][col] == 0) {

                drawRect(BOARD_X + col * CELL + 1,
                         BOARD_Y + row * CELL + 1,
                         CELL - 2, CELL - 2,
                         35, 35, 50);
            }
            else {

                drawCell(row, col, board[row][col]);
            }

            col++;
        }

        row++;
    }
    
}

void drawFallingBlock() {

    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            if (block[row][col] == 1) {

                int x = BOARD_X + (blockX + col) * CELL;
                int y = BOARD_Y + (blockY + row) * CELL;

                drawRect(x + 1, y + 1,
                         CELL - 2, CELL - 2,
                         colors[blockType][0],
                         colors[blockType][1],
                         colors[blockType][2]);
            }

            col++;
        }

        row++;
    }
}

void moveBlock() {

    
    if (is_key_pressed(263)) {

        if (blockX > 0) {
            blockX--;
        }
    }

    
    if (is_key_pressed(262)) {

        if (blockX < COLS - 4) {
            blockX++;
        }
    }

    
    if (is_key_pressed(264)) {

        if (blockY < ROWS - 4) {
            blockY++;
        }
    }

    fallCounter++;

    if (fallCounter >= 30) {

        if (blockY < ROWS - 4) {
            blockY++;
        }

        fallCounter = 0;
    }
}



void drawGame() {

    clearScreen();

    drawBoard();

    drawFallingBlock();


    drawRect(BOARD_X - 3, BOARD_Y - 3,
             COLS * CELL + 6, 3,
             150, 150, 150);

    drawRect(BOARD_X - 3, BOARD_Y + ROWS * CELL,
             COLS * CELL + 6, 3,
             150, 150, 150);

    drawRect(BOARD_X - 3, BOARD_Y - 3,
             3, ROWS * CELL + 6,
             150, 150, 150);

    drawRect(BOARD_X + COLS * CELL,
             BOARD_Y - 3, 3, ROWS * CELL + 6,
             150, 150, 150);
}

int main() {

    img.W = 300;
    img.H = 600;

    initializeBoard();

    while (display(img, 60)) {

       moveBlock();
       drawGame();
    }
       close_display();

    return 0;
}