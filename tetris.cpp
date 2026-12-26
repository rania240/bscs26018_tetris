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

int main(){

    img.W = 384;
    img.H = 576;

    int row = 0;
    int col = 5;

    double lastFall = 0;

    drawBoard();
    drawPiece(row, col);

    while (display(img, 60)){

        if (is_key_pressed('Q')){
            close_display();
            break;
        }

        if (is_key_pressed(263) && col > 0){
            col--;
        }

        if (is_key_pressed(262) && col < 10){
            col++;
        }

        double now = get_time();
        double delay = 0.6;

        if (is_key_down(264)){
            delay = 0.08;
        }

        if (is_key_pressed('R')){
            row = 0;
            col = 5;
            lastFall = now;
        }

        if (now - lastFall >= delay){

            if (row < 16){
                row++;
            }

            lastFall = now;
        }

        drawBoard();
        drawPiece(row, col);
    }

    return 0;
}