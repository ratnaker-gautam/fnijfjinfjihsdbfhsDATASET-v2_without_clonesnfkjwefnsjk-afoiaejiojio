//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 30

void draw_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    draw_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        draw_maze(maze);

        printf("You are at (%d, %d)\n", player_x, player_y);

        char move;
        scanf("%c", &move);

        switch (move) {
            case 'w':
                if (player_y > 0 && maze[player_y - 1][player_x] == 0) {
                    player_y--;
                }
                break;
            case's':
                if (player_y < ROWS - 1 && maze[player_y + 1][player_x] == 0) {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && maze[player_y][player_x - 1] == 0) {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < COLS - 1 && maze[player_y][player_x + 1] == 0) {
                    player_x++;
                }
                break;
            default:
                printf("Invalid move\n");
        }
    }

    return 0;
}