//Falcon-180B DATASET v1.0 Category: Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int maze[HEIGHT][WIDTH];
int player_x, player_y;
int score;

void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    player_x = 0;
    player_y = 0;
    score = 0;
}

void draw_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int move(int dx, int dy) {
    int nx = player_x + dx;
    int ny = player_y + dy;

    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
        if (maze[ny][nx] == 0) {
            player_x = nx;
            player_y = ny;
            return 1;
        }
    }

    return 0;
}

void game_over() {
    printf("Game Over!\n");
    printf("Your score is: %d\n", score);
}

int main() {
    srand(time(NULL));
    init_maze();

    while (1) {
        draw_maze();
        printf("Score: %d\n", score);

        char ch;
        if (scanf(" %c", &ch)!= 1) {
            break;
        }

        switch (ch) {
            case 'w':
                move(0, -1);
                break;
            case 'a':
                move(-1, 0);
                break;
            case's':
                move(0, 1);
                break;
            case 'd':
                move(1, 0);
                break;
            default:
                break;
        }

        if (player_x == WIDTH - 1 && player_y == HEIGHT - 1) {
            game_over();
        }
    }

    return 0;
}