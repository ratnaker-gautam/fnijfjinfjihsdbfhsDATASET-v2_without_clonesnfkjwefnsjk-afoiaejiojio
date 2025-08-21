//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 11

char maze[HEIGHT][WIDTH];

void generate_maze(int x, int y) {
    maze[y][x] = ' ';

    int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};

    srand(time(NULL) + x * y);

    for (int i = 0; i < 8; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] != ' ') {
            int wall = rand() % 2;

            if (wall) {
                maze[y][x] = '+';
                maze[ny][nx] = ' ';
                generate_maze(nx, ny);
            }

            break;
        }
    }
}

int main() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
        }
    }

    int player_x = 1, player_y = 1;
    generate_maze(player_x, player_y);

    while (1) {
        system("clear"); // For Linux/MacOS
        //system("cls");  // For Windows

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == player_y && j == player_x) {
                    printf("@");
                } else {
                    printf("%c", maze[i][j]);
                }
            }
            printf("\n");
        }

        int dx = 0, dy = 0;

        if (maze[player_y][player_x - 1] != '#') {
            dx = -1;
        }
        if (maze[player_y][player_x + 1] != '#') {
            dx = 1;
        }
        if (maze[player_y - 1][player_x] != '#') {
            dy = -1;
        }
        if (maze[player_y + 1][player_x] != '#') {
            dy = 1;
        }

        player_x += dx;
        player_y += dy;
    }

    return 0;
}