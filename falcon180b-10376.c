//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 20

void print_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

bool move(int *x, int *y, char dir) {
    switch (dir) {
        case 'w':
            (*y)--;
            break;
        case 'a':
            (*x)--;
            break;
        case's':
            (*y)++;
            break;
        case 'd':
            (*x)++;
            break;
        default:
            return false;
    }
    return true;
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while (true) {
        system("clear");
        print_maze(maze);
        printf("Player at (%d, %d)\n", player_x, player_y);

        char input;
        scanf(" %c", &input);

        if (move(&player_x, &player_y, input)) {
            if (maze[player_y][player_x] == '#') {
                printf("You hit a wall!\n");
            }
        } else {
            printf("Invalid move.\n");
        }
    }

    return 0;
}