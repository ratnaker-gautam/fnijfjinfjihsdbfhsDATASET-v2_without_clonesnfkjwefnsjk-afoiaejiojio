//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS];
int playerRow, playerCol, score = 0;

void generateMap() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    map[0][0] = '.';
    map[ROWS - 1][COLS - 1] = '.';
}

void printMap() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int move(int dr, int dc) {
    int nr = playerRow + dr, nc = playerCol + dc;
    if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && map[nr][nc]!= '#') {
        playerRow = nr;
        playerCol = nc;
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    generateMap();
    playerRow = 0;
    playerCol = 0;

    while (1) {
        system("clear");
        printMap();
        printf("Score: %d\n", score);

        char ch;
        if (scanf("%c", &ch)!= 1 || ch!= 'w' && ch!= 'a' && ch!='s' && ch!= 'd') {
            continue;
        }

        switch (ch) {
            case 'w':
                move(0, -1);
                break;
            case 'a':
                move(-1, 0);
                break;
            case's':
                move(0, 1);
                break;
            case 'd':
                move(1, 0);
                break;
        }

        if (map[playerRow][playerCol] == 'E') {
            score++;
            generateMap();
        } else if (map[playerRow][playerCol] == '#') {
            printf("You hit a wall and died.\n");
            return 0;
        }
    }

    return 0;
}