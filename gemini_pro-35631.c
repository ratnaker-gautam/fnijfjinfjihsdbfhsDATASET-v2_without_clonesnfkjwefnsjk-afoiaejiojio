//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Dennis Ritchie
#include <stdlib.h>
#include <stdio.h>

#define WIDTH 16
#define HEIGHT 14

char board[HEIGHT][WIDTH+1];

void draw(void)
{
    int x, y;
    for (y=0; y<HEIGHT; y++) {
        for (x=0; x<WIDTH; x++)
          putchar(board[y][x]);
        putchar('\n');
    }
}

int run(void)
{
    int x, y, dx, dy, score, lives;
    lives = 3;
    score = 0;
    x = 0;
    y = 0;
    dx = 0;
    dy = 1;
    board[y][x] = 'P';
    board[HEIGHT-1][WIDTH-1] = 'F';
    while (lives > 0) {
        draw();
        int c;
        if ((c = getchar()) == 'w') {
            dx = 0;
            dy = -1;
        } else if (c == 's') {
            dx = 0;
            dy = 1;
        } else if (c == 'a') {
            dx = -1;
            dy = 0;
        } else if (c == 'd') {
            dx = 1;
            dy = 0;
        } else if (c == 'q')
            return 0;
        x = (x+dx+WIDTH)%WIDTH;
        y = (y+dy+HEIGHT)%HEIGHT;
        if (board[y][x] == 'F') {
            score++;
            board[y][x] = 'P';
            board[HEIGHT-1][WIDTH-1] = 'F';
        } else if (board[y][x] == 'X') {
            lives--;
            board[y][x] = 'P';
        }
    }
    return 0;
}

int main(int argc, char **argv)
{
    int i, j;
    for (i=0; i<HEIGHT; i++) {
        for (j=0; j<WIDTH; j++)
            board[i][j] = 'X';
        board[i][WIDTH] = 0;
    }
    for (i=1; i<WIDTH-1; i++)
        board[0][i] = board[HEIGHT-1][i] = ' ';
    for (i=0; i<HEIGHT; i++) {
        board[i][0] = 0;
        board[i][WIDTH-1] = 0;
    }
    return run();
}