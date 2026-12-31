// Roll number: BSCS26018
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img;
int board[18][12] = {};

int colours[10][3] = {
    {35,31,58},    // Grid
    {55,49,82},    // Empty
    {147,225,245}, // Sky blue
    {255,232,142}, // Yellow
    {202,164,245}, // Lavender
    {147,230,190}, // Mint
    {255,173,202}, // Pink
    {159,176,255}, // Periwinkle
    {255,192,140}, // Peach
    {135,124,177}  // Ghost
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
    while (y < 40){
        int x = 0;
        while (x < 40){
            int shade = colour;
            if (x == 0 || y == 0 || x == 39 || y == 39){
                shade = 0;
            }
            int c = 0;
            while (c < 3){
                img.pic[24+row*40+y][24+col*40+x][c] = colours[shade][c];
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

void box(int x, int y, int w, int h, int colour){
    int r = 0;
    while (r < h){
        int c = 0;
        while (c < w){
            int k = 0;
            while (k < 3){
                img.pic[y+r][x+c][k] = colours[colour][k];
                k++;
            }
            c++;
        }
        r++;
    }
}

void label(int x, int y, const char word[], int size, int colour){
    char font[36][5][6] = {
        {".###.","#...#","#####","#...#","#...#"},
        {"####.","#...#","####.","#...#","####."},
        {".####","#....","#....","#....",".####"},
        {"####.","#...#","#...#","#...#","####."},
        {"#####","#....","####.","#....","#####"},
        {"#####","#....","####.","#....","#...."},
        {".####","#....","#.###","#...#",".###."},
        {"#...#","#...#","#####","#...#","#...#"},
        {"#####","..#..","..#..","..#..","#####"},
        {"..###","...#.","...#.","#..#.",".##.."},
        {"#...#","#..#.","###..","#..#.","#...#"},
        {"#....","#....","#....","#....","#####"},
        {"#...#","##.##","#.#.#","#...#","#...#"},
        {"#...#","##..#","#.#.#","#..##","#...#"},
        {".###.","#...#","#...#","#...#",".###."},
        {"####.","#...#","####.","#....","#...."},
        {".###.","#...#","#...#","#..#.",".##.#"},
        {"####.","#...#","####.","#..#.","#...#"},
        {".####","#....",".###.","....#","####."},
        {"#####","..#..","..#..","..#..","..#.."},
        {"#...#","#...#","#...#","#...#",".###."},
        {"#...#","#...#","#...#",".#.#.","..#.."},
        {"#...#","#...#","#.#.#","##.##","#...#"},
        {"#...#",".#.#.","..#..",".#.#.","#...#"},
        {"#...#",".#.#.","..#..","..#..","..#.."},
        {"#####","...#.","..#..",".#...","#####"},
        {".###.","#..##","#.#.#","##..#",".###."},
        {"..#..",".##..","..#..","..#..",".###."},
        {"####.","....#",".###.","#....","#####"},
        {"####.","....#",".###.","....#","####."},
        {"#..#.","#..#.","#####","...#.","...#."},
        {"#####","#....","####.","....#","####."},
        {".###.","#....","####.","#...#",".###."},
        {"#####","....#","...#.","..#..",".#..."},
        {".###.","#...#",".###.","#...#",".###."},
        {".###.","#...#",".####","....#",".###."}
    };

    int i = 0;
    while (word[i] != 0){
        int index = word[i] - 'A';
        if (word[i] >= '0' && word[i] <= '9') index = 26 + word[i] - '0';
        if (index >= 0 && index < 36){
            int r = 0;
            while (r < 5){
                int c = 0;
                while (c < 5){
                    if (font[index][r][c] == '#'){
                        box(x+c*size, y+r*size, size, size, colour);
                    }
                    c++;
                }
                r++;
            }
        }
        x += 6 * size;
        i++;
    }
}

void number(int x, int y, int value){
    char digits[11] = {};
    int i = 9;
    digits[i] = '0' + value % 10;
    value /= 10;
    while (value > 0){
        i--;
        digits[i] = '0' + value % 10;
        value /= 10;
    }
    int size = 6;
    if (i < 4) size = 3;
    label(x, y, digits + i, size, 3);
}

int main(){
    img.W = 800;
    img.H = 768;
    srand(time(0));

    int row = 0, col = 4, piece = 0;
    int score = 0, lines = 0, level = 1;
    int points[5] = {0,100,300,500,800};
    bool paused = false;
    double pauseTime = 0;
    int nextPiece = 0;
    bool started = false;
    bool spawn = true;
    bool gameOver = false;
    double lastFall = 0;

    while (true){
        if (started && spawn){
            piece = nextPiece;
            nextPiece = rand() % 7;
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

        box(0, 0, 800, 768, 0);
        drawBoard();
        if (started && !gameOver){
            int ghostRow = row;
            while (canMove(ghostRow + 1, col, active)){
                ghostRow++;
            }
            int i = 0;
            while (i < 4){
                int x = 28 + (col + active[i][1]) * 40;
                int y = 28 + (ghostRow + active[i][0]) * 40;
                box(x, y, 32, 32, 9);
                box(x+2, y+2, 28, 28, 1);
                i++;
            }
            drawPiece(row, col, piece);
        }

        box(528, 24, 248, 720, 1);
        label(554, 60, "BLOCK", 7, 6);
        label(554, 106, "BLOOM", 7, 4);
        box(554, 162, 196, 3, 0);
        label(554, 188, "SCORE", 4, 2);
        number(554, 220, score);
        label(554, 270, "LINES", 4, 2);
        number(554, 302, lines);
        label(554, 352, "LEVEL", 4, 2);
        number(554, 384, level);
        box(554, 437, 196, 3, 0);
        if (started && !gameOver){
            label(605, 462, "NEXT", 4, 2);
            int left = 610, top = 502;
            if (nextPiece == 1) left = 624;
            if (nextPiece == 0){
                left = 596;
                top = 488;
            }
            int i = 0;
            while (i < 4){
                int x = left + shapes[nextPiece][i][1] * 28;
                int y = top + shapes[nextPiece][i][0] * 28;
                box(x, y, 26, 26, nextPiece + 2);
                i++;
            }
            box(554, 580, 196, 54, 6);
            if (paused){
                int j = 0;
                while (j < 16){
                    box(580+j, 596+j*7/10, 1, 23-2*(j*7/10), 0);
                    j++;
                }
                label(613, 600, "RESUME", 3, 0);
                box(111, 338, 306, 92, 0);
                label(142, 367, "PAUSED", 7, 6);
            }
            else{
                box(580, 596, 6, 22, 0);
                box(591, 596, 6, 22, 0);
                label(613, 600, "PAUSE", 3, 0);
            }
        }
        else{
            label(554, 490, "UP ROTATE", 3, 5);
            label(554, 536, "DOWN DROP", 3, 5);
            label(554, 582, "P PAUSE", 3, 5);
        }
        label(554, 660, "R RESTART", 3, 5);
        label(554, 698, "Q QUIT", 3, 5);

        if (!started || gameOver){
            box(60, 234, 408, 300, 4);
            box(64, 238, 400, 292, 0);
            if (gameOver) label(79, 279, "GAME OVER", 7, 6);
            else label(102, 284, "BLOCK BLOOM", 5, 6);
            box(144, 358, 240, 68, 5);
            if (gameOver) label(177, 377, "RETRY", 6, 0);
            else label(177, 377, "START", 6, 0);
            box(144, 444, 240, 56, 1);
            label(207, 460, "QUIT", 5, 6);
        }
        if (!display(img, 60)) break;

        bool menu = !started || gameOver;
        Position mouse = get_mouse_pos();
        bool click = menu && is_mouse_left_pressed() &&
                     mouse.x >= 144 && mouse.x < 384;
        bool play = click && mouse.y >= 358 && mouse.y < 426;
        bool quit = click && mouse.y >= 444 && mouse.y < 500;

        if (quit || is_key_pressed('Q')){
            close_display();
            break;
        }

        double now = get_time();
        if (play || (menu && is_key_pressed(257)) ||
            (started && is_key_pressed('R'))){
            nextPiece = rand() % 7;
            paused = false;
            started = true;
            gameOver = false;
            score = 0;
            lines = 0;
            level = 1;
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

        bool pauseClick = is_mouse_left_pressed() &&
                          mouse.x >= 554 && mouse.x < 750 &&
                          mouse.y >= 580 && mouse.y < 634;
        if (!menu && (pauseClick || is_key_pressed('P'))){
            if (paused) lastFall += now - pauseTime;
            else pauseTime = now;
            paused = !paused;
            continue;
        }
        if (paused) continue;

        if (started && !gameOver){
            if (is_key_pressed(263) && canMove(row, col-1, active)) col--;
            if (is_key_pressed(262) && canMove(row, col+1, active)) col++;

            if (is_key_pressed(265)) rotatePiece(row, col, piece);

            double delay = 0.6 - (level - 1) * 0.05;
            if (delay < 0.1) delay = 0.1;
            if (is_key_down(264)) delay = 0.08;

            if (now - lastFall >= delay){
                if (canMove(row+1, col, active)){
                    row++;
                }
                else{
                    lockPiece(row, col, piece);
                    int cleared = clearRows();
                    score += points[cleared] * level;
                    lines += cleared;
                    level = 1 + lines / 10;
                    spawn = true;
                }
                lastFall = now;
            }
        }
    }
    return 0;
}
