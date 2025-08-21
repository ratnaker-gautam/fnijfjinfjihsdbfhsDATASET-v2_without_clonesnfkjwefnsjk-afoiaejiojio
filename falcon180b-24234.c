//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000
#define MAX_ENEMY_SHIPS 50
#define MAX_SHOOTS 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int health;
} EnemyShip;

void initEnemyShips(EnemyShip ships[], int numShips) {
    for (int i = 0; i < numShips; i++) {
        ships[i].position.x = rand() % 100;
        ships[i].position.y = rand() % 100;
        ships[i].health = rand() % 10 + 1;
    }
}

void printEnemyShips(EnemyShip ships[], int numShips) {
    for (int i = 0; i < numShips; i++) {
        printf("Enemy ship at (%d, %d) with %d health\n", ships[i].position.x, ships[i].position.y, ships[i].health);
    }
}

int shoot(Point shootPosition, EnemyShip enemyShips[], int numEnemyShips) {
    for (int i = 0; i < numEnemyShips; i++) {
        if (shootPosition.x == enemyShips[i].position.x && shootPosition.y == enemyShips[i].position.y) {
            enemyShips[i].health--;
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    EnemyShip enemyShips[MAX_ENEMY_SHIPS];
    initEnemyShips(enemyShips, MAX_ENEMY_SHIPS);

    int numShoots = 0;
    while (numShoots < MAX_SHOOTS) {
        Point shootPosition;
        shootPosition.x = rand() % 100;
        shootPosition.y = rand() % 100;

        if (shoot(shootPosition, enemyShips, MAX_ENEMY_SHIPS)) {
            numShoots++;
        }
    }

    int numTrials = 0;
    while (numTrials < MAX_TRIALS) {
        Point shootPosition;
        shootPosition.x = rand() % 100;
        shootPosition.y = rand() % 100;

        if (shoot(shootPosition, enemyShips, MAX_ENEMY_SHIPS)) {
            numTrials++;
        }
    }

    printf("Alien invasion probability: %.2f%%\n", (float)numTrials / MAX_TRIALS * 100);

    return 0;
}