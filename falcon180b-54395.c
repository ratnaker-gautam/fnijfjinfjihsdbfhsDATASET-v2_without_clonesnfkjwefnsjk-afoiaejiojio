//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 30
#define HEIGHT 20

char maze[HEIGHT][WIDTH];
int playerX, playerY;

void generateMaze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    maze[0][0] = 0;
    maze[HEIGHT - 1][WIDTH - 1] = 0;
}

void drawMaze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && maze[newY][newX] == 0) {
        playerX = newX;
        playerY = newY;
    }
}

int main() {
    srand(time(NULL));
    generateMaze();

    while (1) {
        system("clear");
        drawMaze();
        printf("Player: %c\n", 219);
        printf("Score: %d\n", playerY);

        char key;
        scanf("%c", &key);

        switch (key) {
            case 'w':
                movePlayer(0, -1);
                break;
            case's':
                movePlayer(0, 1);
                break;
            case 'a':
                movePlayer(-1, 0);
                break;
            case 'd':
                movePlayer(1, 0);
                break;
            case 'q':
                exit(0);
        }

        if (playerY == HEIGHT - 1) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}