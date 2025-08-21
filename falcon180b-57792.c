//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 20

void init_maze(char maze[ROWS][COLS]);
void print_maze(const char maze[ROWS][COLS]);
bool move(int *x, int *y, int dx, int dy, const char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    init_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while (true) {
        system("clear");
        print_maze(maze);

        if (move(&player_x, &player_y, 0, -1, maze)) {
            printf("You moved up.\n");
        } else if (move(&player_x, &player_y, 0, 1, maze)) {
            printf("You moved down.\n");
        } else if (move(&player_x, &player_y, -1, 0, maze)) {
            printf("You moved left.\n");
        } else if (move(&player_x, &player_y, 1, 0, maze)) {
            printf("You moved right.\n");
        } else {
            printf("You can't move there.\n");
        }
    }

    return 0;
}

void init_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start position
    maze[0][0] = '@';
}

void print_maze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

bool move(int *x, int *y, int dx, int dy, const char maze[ROWS][COLS]) {
    int new_x = *x + dx;
    int new_y = *y + dy;

    if (new_x >= 0 && new_x < COLS && new_y >= 0 && new_y < ROWS && maze[new_y][new_x]!= '#') {
        *x = new_x;
        *y = new_y;
        return true;
    }

    return false;
}