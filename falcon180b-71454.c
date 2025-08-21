//Falcon-180B DATASET v1.0 Category: Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 20
#define NUM_ROWS 10
#define NUM_COLS 10

char maze[HEIGHT][WIDTH];
int player_x, player_y;
int score = 0;

void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 3 == 0? '.' : '#';
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int move(int dx, int dy) {
    int nx, ny;
    nx = player_x + dx;
    ny = player_y + dy;

    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx]!= '#') {
        player_x = nx;
        player_y = ny;
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    init_maze();
    player_x = 0;
    player_y = 0;

    while (1) {
        print_maze();
        if (move(0, 1)) {
            score++;
        }

        if (score == NUM_ROWS * NUM_COLS) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}