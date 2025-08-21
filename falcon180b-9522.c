//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_ITEMS 5
#define NUM_ENEMIES 3
#define NUM_OBSTACLES 2
#define MAX_PLAYERS 4

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char name[20];
    Point position;
    int health;
} Player;

typedef struct {
    char name[20];
    Point position;
    int health;
    int attack;
} Enemy;

typedef struct {
    char name[20];
    Point position;
} Item;

typedef struct {
    char name[20];
    Point position;
    int health;
} Obstacle;

void generateMaze(char maze[NUM_ROOMS][NUM_ROOMS]) {
    int i, j;
    for (i = 0; i < NUM_ROOMS; i++) {
        for (j = 0; j < NUM_ROOMS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void printMaze(const char maze[NUM_ROOMS][NUM_ROOMS]) {
    int i, j;
    for (i = 0; i < NUM_ROOMS; i++) {
        for (j = 0; j < NUM_ROOMS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void initPlayers(Player players[MAX_PLAYERS]) {
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        players[i].position.x = rand() % NUM_ROOMS;
        players[i].position.y = rand() % NUM_ROOMS;
        players[i].health = 100;
    }
}

void initEnemies(Enemy enemies[NUM_ENEMIES]) {
    int i;
    for (i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].position.x = rand() % NUM_ROOMS;
        enemies[i].position.y = rand() % NUM_ROOMS;
        enemies[i].health = 50;
        enemies[i].attack = 10;
    }
}

void initItems(Item items[NUM_ITEMS]) {
    int i;
    for (i = 0; i < NUM_ITEMS; i++) {
        items[i].position.x = rand() % NUM_ROOMS;
        items[i].position.y = rand() % NUM_ROOMS;
    }
}

void initObstacles(Obstacle obstacles[NUM_OBSTACLES]) {
    int i;
    for (i = 0; i < NUM_OBSTACLES; i++) {
        obstacles[i].position.x = rand() % NUM_ROOMS;
        obstacles[i].position.y = rand() % NUM_ROOMS;
        obstacles[i].health = 50;
    }
}

int main() {
    srand(time(NULL));

    char maze[NUM_ROOMS][NUM_ROOMS];
    generateMaze(maze);
    printMaze(maze);

    Player players[MAX_PLAYERS];
    initPlayers(players);

    Enemy enemies[NUM_ENEMIES];
    initEnemies(enemies);

    Item items[NUM_ITEMS];
    initItems(items);

    Obstacle obstacles[NUM_OBSTACLES];
    initObstacles(obstacles);

    return 0;
}