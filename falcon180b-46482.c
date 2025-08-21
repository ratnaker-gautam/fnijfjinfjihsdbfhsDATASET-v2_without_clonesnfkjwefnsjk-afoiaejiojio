//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void draw_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    draw_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        draw_maze(maze);

        char move;
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &move);

        int new_x = player_x;
        int new_y = player_y;

        switch (move) {
            case 'w':
                --new_y;
                break;
            case 'a':
                --new_x;
                break;
            case's':
                ++new_y;
                break;
            case 'd':
                ++new_x;
                break;
            default:
                continue;
        }

        if (maze[new_y][new_x] == '.') {
            player_x = new_x;
            player_y = new_y;
        }
    }

    return 0;
}