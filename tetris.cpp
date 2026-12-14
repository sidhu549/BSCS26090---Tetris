
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

Picture img;

// Board settings
const int ROWS = 20;
const int COLS = 10;
const int CELL = 25;
const int BOARD_X = 25;
const int BOARD_Y = 70;

// Board array
int board[ROWS][COLS];

// RGB colours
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

// STEP 2: Seven Tetris pieces
const int pieces[7][4][4] = {

    // I piece
    {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    },

    // O piece
    {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },

    // T piece
    {
        {0,0,0,0},
        {1,1,1,0},
        {0,1,0,0},
        {0,0,0,0}
    },

    // S piece
    {
        {0,0,0,0},
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0}
    },

    // Z piece
    {
        {0,0,0,0},
        {1,1,0,0},
        {0,1,1,0},
        {0,0,0,0}
    },

    // J piece
    {
        {0,0,0,0},
        {1,0,0,0},
        {1,1,1,0},
        {0,0,0,0}
    },

    // L piece
    {
        {0,0,0,0},
        {0,0,1,0},
        {1,1,1,0},
        {0,0,0,0}
    }
};

// Current falling piece
int currentPiece = 0;
int pieceX = 3;
int pieceY = 0;


// STEP 1: Draw rectangle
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


// STEP 1: Draw one board cell
void drawCell(int row, int col, int color) {

    int x = BOARD_X + col * CELL;
    int y = BOARD_Y + row * CELL;

    drawRect(x + 1, y + 1,
             CELL - 2, CELL - 2,
             colors[color][0],
             colors[color][1],
             colors[color][2]);
}


// STEP 1: Clear screen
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


// STEP 1: Initialize board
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


// STEP 1: Draw board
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


// STEP 1: Draw complete screen
void drawGame() {

    clearScreen();

    drawBoard();

    // Board borders
    drawRect(BOARD_X - 3, BOARD_Y - 3,
             COLS * CELL + 6, 3,
             150, 150, 150);

    drawRect(BOARD_X - 3, BOARD_Y + ROWS * CELL,
             COLS * CELL + 6, 3,
             150, 150, 150);

    drawRect(BOARD_X - 3, BOARD_Y - 3,
             3, ROWS * CELL + 6,
             150, 150, 150);

    drawRect(BOARD_X + COLS * CELL, BOARD_Y - 3,
             3, ROWS * CELL + 6,
             150, 150, 150);
}


// STEP 2: Create a random piece
void createPiece() {

    currentPiece = rand() % 7;

    pieceX = 3;
    pieceY = 0;
}


// STEP 2: Draw falling piece
void drawFallingPiece() {

    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            if (pieces[currentPiece][row][col] == 1) {

                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (boardRow >= 0 && boardRow < ROWS &&
                    boardCol >= 0 && boardCol < COLS) {

                    drawCell(boardRow, boardCol,
                             currentPiece + 1);
                }
            }

            col++;
        }

        row++;
    }
}



int main() {

    img.W = 300;
    img.H = 600;

    initializeBoard();

    createPiece();

    while (true) {

        drawGame();

        drawFallingPiece();

        if (!display(img, 60)) {
            break;
        }
    }

    return 0;
}