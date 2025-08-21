//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void create_maze(char maze[ROWS][COLS]);
void print_maze(const char maze[ROWS][COLS]);
int move(int x, int y, int dx, int dy, char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    create_maze(maze);
    print_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        print_maze(maze);

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                player_y -= 1;
                if (move(player_x, player_y, 0, -1, maze)) {
                    player_x -= 1;
                }
                break;
            case's':
                player_y += 1;
                if (move(player_x, player_y, 0, 1, maze)) {
                    player_x += 1;
                }
                break;
            case 'a':
                player_x -= 1;
                if (move(player_x, player_y, -1, 0, maze)) {
                    player_y -= 1;
                }
                break;
            case 'd':
                player_x += 1;
                if (move(player_x, player_y, 1, 0, maze)) {
                    player_y += 1;
                }
                break;
            default:
                break;
        }
    }

    return 0;
}

void create_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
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