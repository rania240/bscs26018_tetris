// Roll number: BSCS26018
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img;
int board[18][12] = {};

int colours[9][3] = {
    {35,31,58},    // Grid
    {55,49,82},    // Empty
    {147,225,245}, // Sky blue
    {255,232,142}, // Yellow
    {202,164,245}, // Lavender
    {147,230,190}, // Mint
    {255,173,202}, // Pink
    {159,176,255}, // Periwinkle
    {255,192,140}  // Peach
};

int active[4][2];
int shapes[7][4][2] = {
    {{1,0},{1,1},{1,2},{1,3}},
    {{0,0},{0,1},{1,0},{1,1}},
    {{0,1},{1,0},{1,1},{1,2}},
    {{0,1},{0,2},{1,0},{1,1}},
    {{0,0},{0,1},{1,1},{1,2}},
    {{0,0},{1,0},{1,1},{1,2}},
    {{0,2},{1,0},{1,1},{1,2}}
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
                img.pic[row*32+y][col*32+x][c] = colours[shade][c];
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

void drawPiece(int row, int col, int piece){
    int i = 0;
    while (i < 4){
        int r = row + active[i][0];
        int c = col + active[i][1];
        drawCell(r, c, piece + 2);
        i++;
    }
}

bool canMove(int row, int col, int cells[][2]){
    int i = 0;
    while (i < 4){
        int r = row + cells[i][0];
        int c = col + cells[i][1];
        if (r < 0 || r >= 18 || c < 0 || c >= 12){
            return false;
        }
        if (board[r][c] != 0){
            return false;
        }
        i++;
    }
    return true;
}

void rotatePiece(int row, int col, int piece){
    if (piece == 1) return;

    int turned[4][2];
    int size = 3;
    if (piece == 0) size = 4;

    int i = 0;
    while (i < 4){
        turned[i][0] = active[i][1];
        turned[i][1] = size - 1 - active[i][0];
        i++;
    }

    if (canMove(row, col, turned)){
        i = 0;
        while (i < 4){
            active[i][0] = turned[i][0];
            active[i][1] = turned[i][1];
            i++;
        }
    }
}

void lockPiece(int row, int col, int piece){
    int i = 0;
    while (i < 4){
        int r = row + active[i][0];
        int c = col + active[i][1];
        board[r][c] = piece + 1;
        i++;
    }
}

int clearRows(){
    int row = 17;
    int cleared = 0;

    while (row >= 0){
        int col = 0;
        while (col < 12 && board[row][col] != 0){
            col++;
        }

        if (col == 12){
            int r = row;
            while (r > 0){
                col = 0;
                while (col < 12){
                    board[r][col] = board[r-1][col];
                    col++;
                }
                r--;
            }

            col = 0;
            while (col < 12){
                board[0][col] = 0;
                col++;
            }
            cleared++;
        }
        else{
            row--;
        }
    }
    return cleared;
}

int main(){
    img.W = 384;
    img.H = 576;
    srand(time(0));

    int row = 0, col = 4, piece = 0;
    bool spawn = true;
    bool gameOver = false;
    double lastFall = 0;

    while (true){
        if (spawn){
            piece = rand() % 7;
            int i = 0;
            while (i < 4){
                active[i][0] = shapes[piece][i][0];
                active[i][1] = shapes[piece][i][1];
                i++;
            }
            row = 0;
            col = 4;
            if (piece == 1) col = 5;
            spawn = false;
            gameOver = !canMove(row, col, active);
            if (gameOver){
                cout << "Game Over! Press R to restart." << endl;
            }
        }

        drawBoard();
        if (!gameOver) drawPiece(row, col, piece);
        if (!display(img, 60)) break;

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
            lastFall = now;
            spawn = true;
            continue;
        }

        if (!gameOver){
            if (is_key_pressed(263) && canMove(row, col-1, active)) col--;
            if (is_key_pressed(262) && canMove(row, col+1, active)) col++;

            if (is_key_pressed(265)) rotatePiece(row, col, piece);

            double delay = 0.6;
            if (is_key_down(264)) delay = 0.08;

            if (now - lastFall >= delay){
                if (canMove(row+1, col, active)){
                    row++;
                }
                else{
                    lockPiece(row, col, piece);
                    int cleared = clearRows();
                    if (cleared > 0){
                        cout << "Rows cleared: " << cleared << endl;
                    }
                    spawn = true;
                }
                lastFall = now;
            }
        }
    }
    return 0;
}
