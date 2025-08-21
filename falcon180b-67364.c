//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 30
#define NUM_ENEMIES 10
#define INITIAL_SCORE 100
#define ENEMY_SCORE 10

char map[MAX_ROWS][MAX_COLS];
int playerRow, playerCol;
int score;
int numEnemies;
int enemyRow[NUM_ENEMIES];
int enemyCol[NUM_ENEMIES];

void generateMap() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    playerRow = rand() % MAX_ROWS;
    playerCol = rand() % MAX_COLS;
    while (map[playerRow][playerCol]!= '.') {
        playerRow = rand() % MAX_ROWS;
        playerCol = rand() % MAX_COLS;
    }
    map[playerRow][playerCol] = 'P';
    for (int i = 0; i < NUM_ENEMIES; i++) {
        do {
            enemyRow[i] = rand() % MAX_ROWS;
            enemyCol[i] = rand() % MAX_COLS;
        } while (map[enemyRow[i]][enemyCol[i]]!= '.');
        map[enemyRow[i]][enemyCol[i]] = 'E';
    }
    numEnemies = NUM_ENEMIES;
}

void drawMap() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int move(int row, int col, int dr, int dc) {
    if (row < 0 || row >= MAX_ROWS || col < 0 || col >= MAX_COLS) {
        return 0;
    }
    if (map[row][col] == '#') {
        return 0;
    }
    if (map[row][col] == 'E') {
        score -= ENEMY_SCORE;
        numEnemies--;
        map[row][col] = '.';
        return 1;
    }
    map[row][col] = '.';
    map[row + dr][col + dc] = 'P';
    return 0;
}

void gameOver() {
    printf("Game over! Your score is %d.\n", score);
    exit(0);
}

int main() {
    srand(time(NULL));
    generateMap();
    drawMap();
    int dr, dc;
    while (1) {
        printf("Enter movement (w/a/s/d): ");
        scanf("%c", &dr);
        getchar();
        scanf("%c", &dc);
        if (move(playerRow, playerCol, dr, dc)) {
            drawMap();
            if (numEnemies == 0) {
                gameOver();
            }
        } else {
            printf("Invalid move.\n");
        }
    }
    return 0;
}