//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 5
#define BOMB '*'
#define EMPTY '.'
#define SIZE 10

typedef struct {
    int x, y;
} position;

int board[HEIGHT][WIDTH];
position bombs[SIZE];

void generate_bombs(void) {
    int i, j, index = 0;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i >= 2 && i <= HEIGHT - 2 && j >= 2 && j <= WIDTH - 2) {
                bombs[index++] = (position) { i, j };
            }
        }
    }
}

void print_board(void) {
    int i, j, count, x, y;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            count = 0;
            for (x = i - 1; x <= i + 1; x++) {
                for (y = j - 1; y <= j + 1; y++) {
                    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && board[x][y] == BOMB) {
                        count++;
                    }
                }
            }
            if (board[i][j] == BOMB) {
                printf("%c%c", BOMB, count > 0 ? count + '0' : ' ');
            } else {
                printf("%c%c", EMPTY, count);
            }
        }
        printf("\n");
    }
}

void place_bombs(void) {
    int i, r, g, b;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        do {
            bombs[i].x = rand() % HEIGHT;
            bombs[i].y = rand() % WIDTH;
        } while (board[bombs[i].x][bombs[i].y] != EMPTY);
        board[bombs[i].x][bombs[i].y] = BOMB;
    }
}

int main(void) {
    int i;
    generate_bombs();
    place_bombs();
    for (i = 0; i < HEIGHT; i++) {
        memset(&board[i][0], EMPTY, sizeof(board[i][0]) * WIDTH);
    }
    print_board();
    return 0;
}