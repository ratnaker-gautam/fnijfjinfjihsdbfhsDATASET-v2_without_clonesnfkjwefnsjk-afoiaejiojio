//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void init_maze(char maze[ROWS][COLS]);
void print_maze(const char maze[ROWS][COLS]);
int move(int x, int y, int dx, int dy, char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    init_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        print_maze(maze);

        char key;
        scanf("%c", &key);

        switch (key) {
            case 'w':
            case 'W':
                player_y -= 1;
                break;
            case's':
            case 'S':
                player_y += 1;
                break;
            case 'a':
            case 'A':
                player_x -= 1;
                break;
            case 'd':
            case 'D':
                player_x += 1;
                break;
            default:
                continue;
        }

        player_x = (player_x + COLS) % COLS;
        player_y = (player_y + ROWS) % ROWS;

        if (maze[player_y][player_x] == '#') {
            printf("You hit a wall!\n");
        } else {
            move(player_x, player_y, 0, 0, maze);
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

    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = '.';
}

void print_maze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int move(int x, int y, int dx, int dy, char maze[ROWS][COLS]) {
    int nx = x + dx;
    int ny = y + dy;

    if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS && maze[ny][nx] == '.') {
        maze[y][x] = '.';
        maze[ny][nx] = '@';
        return 1;
    }

    return 0;
}