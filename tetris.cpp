// Roll number: BSCS26018
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img;
int board[18][12] = {};

int theme = 0;
int style = 0;
bool rainbow = false;
int rainbowColours[4] = {6,3,5,2};

int colours[4][10][3] = {{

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
},{
    {13,11,32},{38,27,63},{0,240,255},{255,249,47},{193,118,255},
    {60,255,144},{255,89,189},{107,150,255},{255,139,40},{146,124,192}
},{
    {7,36,58},{14,62,88},{137,231,255},{255,228,161},{154,196,255},
    {94,229,206},{255,158,150},{112,162,249},{190,245,166},{94,156,184}
},{
    {53,24,52},{84,42,68},{255,196,160},{255,227,139},{232,157,233},
    {255,173,108},{255,143,163},{182,170,255},{161,224,212},{177,111,141}
}};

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

void drawCell(int row, int col, int colour, int offsetX = 0, int offsetY = 0){
    int y = 0;
    while (y < 48){
        int x = 0;
        while (x < 48){
            int shade = colour;
            if (x == 0 || y == 0 || x == 47 || y == 47){
                shade = 0;
            }
            int c = 0;
            while (c < 3){
                int value = colours[theme][shade][c];
                if (shade >= 2){
                    if (style == 1 && (x < 5 || y < 5)) value = (value + 255) / 2;
                    if (style == 1 && (x > 42 || y > 42)) value = value * 3 / 4;
                    if (style == 2 && x >= 5 && x < 43 && y >= 5 && y < 43){
                        value = colours[theme][1][c];
                    }
                }
                img.pic[24+row*48+y+offsetY][16+col*48+x+offsetX][c] = value;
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
        int colour = piece + 2;
        if (rainbow) colour = rainbowColours[i];
        drawCell(r, c, colour);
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
        if (rainbow) board[r][c] = rainbowColours[i] - 1;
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
                img.pic[y+r][x+c][k] = colours[theme][colour][k];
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
    img.W = 864;
    img.H = 912;
    srand(time(0));

    int row = 0, col = 4, piece = 0;
    int score = 0, lines = 0, level = 1;
    int points[5] = {0,100,300,500,800};
    bool paused = false;
    double pauseTime = 0;
    int nextPiece = 0;
    bool nextRainbow = false;
    int best = 0;
    int difficulty = 1;
    double speeds[3] = {0.8, 0.6, 0.4};
    const char themes[4][7] = {"PASTEL","NEON","OCEAN","SUNSET"};
    const char modes[3][7] = {"EASY","MEDIUM","HARD"};
    const char styles[3][8] = {"FLAT","GLOSSY","OUTLINE"};
    bool started = false;
    bool spawn = true;
    bool gameOver = false;
    double lastFall = 0;

    while (true){
        if (started && spawn){
            piece = nextPiece;
            rainbow = nextRainbow;
            nextPiece = rand() % 7;
            nextRainbow = rand() % 10 == 0;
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

        box(0, 0, 864, 912, 0);
        drawBoard();
        if (started && !gameOver){
            int ghostRow = row;
            while (canMove(ghostRow + 1, col, active)){
                ghostRow++;
            }
            int i = 0;
            while (i < 4){
                int x = 20 + (col + active[i][1]) * 48;
                int y = 28 + (ghostRow + active[i][0]) * 48;
                box(x, y, 40, 40, 9);
                box(x+2, y+2, 36, 36, 1);
                i++;
            }
            drawPiece(row, col, piece);
        }

        box(602, 24, 246, 864, 1);
        label(627, 60, "BLOCK", 7, 6);
        label(627, 113, "BLOOM", 7, 4);
        box(627, 179, 196, 3, 0);
        label(627, 199, "SCORE", 4, 2);
        number(627, 229, score);
        label(627, 275, "LINES", 4, 2);
        number(627, 305, lines);
        label(627, 351, "LEVEL", 4, 2);
        number(627, 381, level);
        label(627, 427, "BEST", 4, 2);
        number(627, 457, best);
        box(627, 501, 196, 3, 0);
        if (started && !gameOver){
            label(678, 530, "NEXT", 4, 2);
            int left = 683, top = 587;
            if (nextPiece == 1) left = 697;
            if (nextPiece == 0){
                left = 669;
                top = 573;
            }
            int i = 0;
            while (i < 4){
                int x = left + shapes[nextPiece][i][1] * 28;
                int y = top + shapes[nextPiece][i][0] * 28;
                int colour = nextPiece + 2;
                if (nextRainbow) colour = rainbowColours[i];
                box(x, y, 26, 26, colour);
                if (style == 1) box(x, y, 26, 3, 3);
                if (style == 2) box(x+3, y+3, 20, 20, 1);
                i++;
            }
            box(627, 668, 196, 54, 6);
            if (paused){
                int j = 0;
                while (j < 16){
                    box(653+j, 684+j*7/10, 1, 23-2*(j*7/10), 0);
                    j++;
                }
                label(686, 688, "RESUME", 3, 0);
                box(151, 410, 306, 92, 0);
                label(182, 439, "PAUSED", 7, 6);
            }
            else{
                box(653, 684, 6, 22, 0);
                box(664, 684, 6, 22, 0);
                label(686, 688, "PAUSE", 3, 0);
            }
            box(627, 740, 52, 50, 5);
            const char arrow[9][10] = {
                "...####..","..#....#.","##......#","##......#",
                "####....#","........#",".#......#","..#....#.","...####.."
            };
            int r = 0;
            while (r < 9){
                int c = 0;
                while (c < 9){
                    if (arrow[r][c] == '#') box(639+c*3, 752+r*3, 3, 3, 0);
                    c++;
                }
                r++;
            }
            box(689, 740, 134, 50, 0);
            box(701, 759, 12, 12, 6);
            label(723, 760, "END GAME", 2, 6);
        }

        if (!started || gameOver){
            box(88, 160, 432, 592, 4);
            box(92, 164, 424, 584, 0);
            if (gameOver) label(119, 198, "GAME OVER", 7, 6);
            else label(142, 200, "BLOCK BLOOM", 5, 6);
            label(180, 262, "CLICK TO CHANGE", 3, 5);
            int i = 0;
            while (i < 3){
                box(120, 302+i*72, 368, 56, 1);
                i++;
            }
            label(136, 322, "THEME", 3, 2);
            label(340, 322, themes[theme], 3, 3);
            label(136, 394, "DIFFICULTY", 3, 2);
            label(340, 394, modes[difficulty], 3, 3);
            label(136, 466, "BLOCKS", 3, 2);
            label(340, 466, styles[style], 3, 3);
            i = 0;
            while (i < 7){
                drawCell(11, 2+i, i+2, 24, -23);
                i++;
            }
            box(184, 604, 240, 60, 5);
            if (gameOver) label(217, 619, "RETRY", 6, 0);
            else label(217, 619, "START", 6, 0);
            box(184, 678, 240, 48, 1);
            label(258, 692, "QUIT", 4, 6);
        }
        if (!display(img, 60)) break;

        bool menu = !started || gameOver;
        Position mouse = get_mouse_pos();
        bool control = !menu && is_mouse_left_pressed() &&
                       mouse.y >= 740 && mouse.y < 790;
        bool restart = control && mouse.x >= 627 && mouse.x < 679;
        if (control && mouse.x >= 689 && mouse.x < 823){
            gameOver = true;
            paused = false;
            continue;
        }

        if (menu && is_mouse_left_pressed() && mouse.x >= 120 && mouse.x < 488){
            if (mouse.y >= 302 && mouse.y < 358) theme = (theme + 1) % 4;
            if (mouse.y >= 374 && mouse.y < 430) difficulty = (difficulty + 1) % 3;
            if (mouse.y >= 446 && mouse.y < 502) style = (style + 1) % 3;
        }
        bool click = menu && is_mouse_left_pressed() &&
                     mouse.x >= 184 && mouse.x < 424;
        bool play = click && mouse.y >= 604 && mouse.y < 664;
        bool quit = click && mouse.y >= 678 && mouse.y < 726;

        if (quit || is_key_pressed('Q')){
            close_display();
            break;
        }

        double now = get_time();
        if (restart || play || (menu && is_key_pressed(257)) ||
            (started && is_key_pressed('R'))){
            nextPiece = rand() % 7;
            nextRainbow = rand() % 10 == 0;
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
                          mouse.x >= 627 && mouse.x < 823 &&
                          mouse.y >= 668 && mouse.y < 722;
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

            double delay = speeds[difficulty] - (level - 1) * 0.05;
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
                    if (rainbow) score += 50;
                    if (score > best) best = score;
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
