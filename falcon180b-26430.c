//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 25
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generateMaze() {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if ((y % 2 == 0 && x % 2 == 0) || (y % 2 == 1 && x % 2 == 1)) {
                maze[y][x] = 1;
            } else {
                maze[y][x] = 0;
            }
        }
    }

    int startX = rand() % WIDTH;
    int startY = rand() % HEIGHT;

    while (maze[startY][startX] == 1) {
        startX = rand() % WIDTH;
        startY = rand() % HEIGHT;
    }

    maze[startY][startX] = 2;
}

void printMaze(int x, int y) {
    if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT) {
        return;
    }

    if (maze[y][x] == 1) {
        printf("#");
    } else if (maze[y][x] == 2) {
        printf("S");
    } else {
        printf(" ");
    }
}

int main() {
    srand(time(NULL));

    generateMaze();

    int x = 0, y = 0;

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printMaze(x, y);
            }
            printf("\n");
        }

        if (maze[y][x] == 2) {
            break;
        }

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                if (x > 0 && maze[y][x - 1]!= 1) {
                    x--;
                }
                break;
            case's':
                if (y < HEIGHT - 1 && maze[y + 1][x]!= 1) {
                    y++;
                }
                break;
            case 'a':
                if (x < WIDTH - 1 && maze[y][x + 1]!= 1) {
                    x++;
                }
                break;
            case 'd':
                if (y > 0 && maze[y - 1][x]!= 1) {
                    y--;
                }
                break;
            default:
                break;
        }

        if (maze[y][x] == 2) {
            break;
        }
    }

    return 0;
}