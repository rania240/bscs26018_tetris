// Roll number: BSCS26018

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img;

int board[18][12] = {};

int colours[3][3] = {
    {35, 31, 58},     // Grid
    {55, 49, 82},     // Empty cell
    {255, 173, 202}   // Pink
};

void drawCell(int row, int col, int colour){

    int y = 0;

    while (y < 32){

        int x = 0;

        while (x < 32){

            int shade = colour;

            if (x == 0 || y == 0 || x == 31 || y == 31){
                shade = 0;
            }

            int c = 0;

            while (c < 3){

                img.pic[row * 32 + y][col * 32 + x][c]
                = colours[shade][c];

                c++;
            }

            x++;
        }

        y++;
    }
}

void drawBoard(){

    int row = 0;

    while (row < 18){

        int col = 0;

        while (col < 12){

            drawCell(row, col, board[row][col] + 1);

            col++;
        }

        row++;
    }
}

void drawPiece(int row, int col){

    drawCell(row, col, 2);
    drawCell(row + 1, col, 2);
    drawCell(row + 1, col + 1, 2);
}

bool canMove(int row, int col){

    if (row < 0 || row + 1 >= 18 ||
        col < 0 || col + 1 >= 12){

        return false;
    }

    if (board[row][col] != 0 ||
        board[row + 1][col] != 0 ||
        board[row + 1][col + 1] != 0){

        return false;
    }

    return true;
}

void lockPiece(int row, int col){

    board[row][col] = 1;
    board[row + 1][col] = 1;
    board[row + 1][col + 1] = 1;
}

int main(){

    img.W = 384;
    img.H = 576;

    int row = 0;
    int col = 5;

    double lastFall = 0;

    bool gameOver = false;

    drawBoard();
    drawPiece(row, col);

    while (display(img, 60)){

        if (is_key_pressed('Q')){
            close_display();
            break;
        }

        double now = get_time();

        if (is_key_pressed('R')){

            int i = 0;

            while (i < 18){

                int j = 0;

                while (j < 12){

                    board[i][j] = 0;
                    j++;
                }

                i++;
            }

            row = 0;
            col = 5;
            lastFall = now;
            gameOver = false;
        }

        if (!gameOver){

            if (is_key_pressed(263) &&
                canMove(row, col - 1)){

                col--;
            }

            if (is_key_pressed(262) &&
                canMove(row, col + 1)){

                col++;
            }

            double delay = 0.6;

            if (is_key_down(264)){
                delay = 0.08;
            }

            if (now - lastFall >= delay){

                if (canMove(row + 1, col)){

                    row++;
                }

                else{

                    lockPiece(row, col);

                    row = 0;
                    col = 5;

                    if (!canMove(row, col)){

                        gameOver = true;

                        cout << "Game Over!" << endl;
                        cout << "Press R to restart" << endl;
                    }
                }

                lastFall = now;
            }
        }

        drawBoard();

        if (!gameOver){
            drawPiece(row, col);
        }
    }

    return 0;
}