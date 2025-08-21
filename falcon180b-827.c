//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS] = {
    "                  ",
    "                  ",
    "                  ",
    "                  ",
    "                  ",
    "                  ",
    "                  ",
    "                  ",
    "                  ",
    "                  "
};

void drawMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    drawMap();

    int playerX = 0;
    int playerY = 0;

    while (1) {
        system("clear");
        drawMap();

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                if (playerY > 0 && map[playerY - 1][playerX]!= '#') {
                    playerY--;
                }
                break;
            case's':
                if (playerY < ROWS - 1 && map[playerY + 1][playerX]!= '#') {
                    playerY++;
                }
                break;
            case 'a':
                if (playerX > 0 && map[playerY][playerX - 1]!= '#') {
                    playerX--;
                }
                break;
            case 'd':
                if (playerX < COLS - 1 && map[playerY][playerX + 1]!= '#') {
                    playerX++;
                }
                break;
            default:
                break;
        }

        if (map[playerY][playerX] == 'E') {
            printf("You escaped the haunted house!\n");
            exit(0);
        }
    }

    return 0;
}