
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
// RGB colours
const int colors[9][3] = {
    {20,20,30},
    {255,255,255},
    {240,220,0},
    {170,0,220},
    {0,220,0},
    {220,0,0},
    {0,80,220},
    {240,130,0},
    {255,0,255}
};

// Seven Tetris pieces
const int pieces[8][4][4] = {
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
    },

    // Vertical I piece
    {
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0}
    }
};

// Current falling piece
int currentPiece = 0;
int pieceX = 3;
int pieceY = 0;

// Time for automatic falling
int fallCounter = 0;


//  rectangle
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


// one board cell
void drawCell(int row, int col, int color) {

    int x = BOARD_X + col * CELL;
    int y = BOARD_Y + row * CELL;

    drawRect(x + 1, y + 1,
             CELL - 2, CELL - 2,
             colors[color][0],
             colors[color][1],
             colors[color][2]);
}


//Clearing screen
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


//  Initializing board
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


//  Drawing board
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


// Drawing complete screen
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


//  Creating a random piece
void createPiece() {

   currentPiece = rand() % 8;
cout << "New piece: " << currentPiece << endl;
    pieceX = 3;
    pieceY = 0;
}


// Drawing falling piece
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


//Checking if a position is inside the board
bool isInsideBoard(int row, int col) {

    if (row < 0 || row >= ROWS ||
        col < 0 || col >= COLS) {

        return false;
    }

    return true;
}


//  Checking if a board cell is empty
bool isCellEmpty(int row, int col) {

    if (board[row][col] == 0) {
        return true;
    }

    return false;
}


//  Checking whether the piece can move
bool canMove(int newX, int newY) {

    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            if (pieces[currentPiece][row][col] == 1) {

                int boardRow = newY + row;
                int boardCol = newX + col;

                if (!isInsideBoard(boardRow, boardCol)) {
                    return false;
                }

                if (!isCellEmpty(boardRow, boardCol)) {
                    return false;
                }
            }

            col++;
        }

        row++;
    }

    return true;
}


// Moving piece left
void moveLeft() {

    if (canMove(pieceX - 1, pieceY)) {
        pieceX--;
    }
}


// Moving piece right
void moveRight() {

    if (canMove(pieceX + 1, pieceY)) {
        pieceX++;
    }
}


// Saving the piece in the board
void savePiece() {

    int row = 0;

    while (row < 4) {

        int col = 0;

        while (col < 4) {

            if (pieces[currentPiece][row][col] == 1) {

                int boardRow = pieceY + row;
                int boardCol = pieceX + col;

                if (isInsideBoard(boardRow, boardCol)) {
                    board[boardRow][boardCol] = currentPiece + 1;
                }
            }

            col++;
        }

        row++;
    }
}


// Creating the next piece
void createNextPiece() {

    createPiece();
}


// Moving piece down
void moveDown() {

    if (canMove(pieceX, pieceY + 1)) {

        pieceY++;
    }

    else {

        savePiece();
        createNextPiece();
    }
}


//  Handling keyboard input
void handleInput() {

    if (is_key_pressed(263)) {
        moveLeft();
    }

    if (is_key_pressed(262)) {
        moveRight();
    }

    if (is_key_pressed(264)) {
        moveDown();
    }
}


//  Automatically move piece down
void updateFallingPiece() {

    fallCounter++;

    if (fallCounter >= 30) {

        cout << "Moving piece down" << endl;

        moveDown();

        fallCounter = 0;
    }
}



//  Updating the game
void updateGame() {

    handleInput();

    updateFallingPiece();
}


// MAIN FUNCTION

int main() {

    img.W = 300;
    img.H = 600;

    srand(time(0));

    initializeBoard();
    createPiece();

 fallCounter = 0;

    while (true) {

        drawGame();

        drawFallingPiece();

        if (!display(img, 60)) {
            break;
        }

        
        updateGame();
    }

    return 0;
}
