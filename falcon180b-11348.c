//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void generate_maze(char maze[ROWS][COLS]);
void print_maze(const char maze[ROWS][COLS]);
int check_win(int x, int y);
void move(char maze[ROWS][COLS], int *x, int *y, int dx, int dy);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while (!check_win(player_x, player_y)) {
        system("clear");
        print_maze(maze);
        move(maze, &player_x, &player_y, 0, 1);
        usleep(100000); // Delay for smooth animation
    }

    printf("Congratulations! You have reached the end of the maze.\n");

    return 0;
}

void generate_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
}

void print_maze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int check_win(int x, int y) {
    return x == COLS - 1 && y == ROWS - 1;
}

void move(char maze[ROWS][COLS], int *x, int *y, int dx, int dy) {
    int new_x = *x + dx;
    int new_y = *y + dy;

    if (new_x >= 0 && new_x < COLS && new_y >= 0 && new_y < ROWS && maze[new_y][new_x]!= '#') {
        *x = new_x;
        *y = new_y;
    }
}