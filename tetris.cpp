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

int main(){

    img.W = 384;
    img.H = 576;

    drawBoard();

    while (display(img, 60)){

        if (is_key_pressed('Q')){
            close_display();
            break;
        }
    }

    return 0;
}