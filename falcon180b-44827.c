//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void init_maze(char maze[ROWS][COLS]);
void print_maze(const char maze[ROWS][COLS]);
void move(int *x, int *y, int dx, int dy);
int check_win(const char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    init_maze(maze);
    int player_x = 0, player_y = 0;

    while (!check_win(maze)) {
        system("clear");
        print_maze(maze);
        move(&player_x, &player_y, 0, -1);
        usleep(100000);
    }

    printf("Congratulations! You have escaped the haunted house!\n");
    return 0;
}

void init_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set starting position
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

void move(int *x, int *y, int dx, int dy) {
    if (*x + dx >= 0 && *x + dx < COLS && *y + dy >= 0 && *y + dy < ROWS) {
        *x += dx;
        *y += dy;
    }
}

int check_win(const char maze[ROWS][COLS]) {
    int exit_x = COLS - 1;
    int exit_y = ROWS - 1;

    if (maze[exit_y][exit_x] == '@') {
        return 1;
    }

    return 0;
}