//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define UP 'w'
#define DOWN's'
#define LEFT 'a'
#define RIGHT 'd'

int maze[HEIGHT][WIDTH];
int player_x, player_y;
int score;

void generate_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void draw_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void move_player(char direction) {
    int new_x, new_y;
    switch (direction) {
        case UP:
            new_y = player_y - 1;
            break;
        case DOWN:
            new_y = player_y + 1;
            break;
        case LEFT:
            new_x = player_x - 1;
            break;
        case RIGHT:
            new_x = player_x + 1;
            break;
    }
    if (maze[new_y][new_x] == 0) {
        player_x = new_x;
        player_y = new_y;
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    player_x = 0;
    player_y = 0;
    score = 0;

    while (1) {
        draw_maze();
        printf("\nScore: %d\n", score);
        char input;
        scanf("%c", &input);
        move_player(input);
        if (maze[player_y][player_x] == 1) {
            printf("Game Over!\n");
            break;
        }
        score++;
    }

    return 0;
}