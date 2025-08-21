//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5
#define PLAYER 'P'
#define MONSTER 'M'
#define EMPTY '.'
#define WALL '#'
#define TREASURE 'T'

char map[MAP_HEIGHT][MAP_WIDTH];
int playerX, playerY;

void initializeMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j] = WALL; // creating walls
            } else {
                map[i][j] = EMPTY; // empty space
            }
        }
    }
}

void placePlayer() {
    playerX = 1 + rand() % (MAP_HEIGHT - 2);
    playerY = 1 + rand() % (MAP_WIDTH - 2);
    map[playerX][playerY] = PLAYER; // placing player on map
}

void placeMonsters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        int monsterX, monsterY;
        do {
            monsterX = 1 + rand() % (MAP_HEIGHT - 2);
            monsterY = 1 + rand() % (MAP_WIDTH - 2);
        } while (map[monsterX][monsterY] != EMPTY);
        map[monsterX][monsterY] = MONSTER; // placing monster
    }
}

void placeTreasure() {
    int treasureX, treasureY;
    do {
        treasureX = 1 + rand() % (MAP_HEIGHT - 2);
        treasureY = 1 + rand() % (MAP_WIDTH - 2);
    } while (map[treasureX][treasureY] != EMPTY);
    map[treasureX][treasureY] = TREASURE; // placing treasure
}

void printMap() {
    printf("\n");
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int newX, int newY) {
    if (map[newX][newY] == WALL) {
        printf("Collision with wall!\n");
        return;
    }
    
    if (map[newX][newY] == MONSTER) {
        printf("You encountered a monster!\n");
        exit(0);
    }

    if (map[newX][newY] == TREASURE) {
        printf("Congratulations! You found the treasure!\n");
        exit(0);
    }

    map[playerX][playerY] = EMPTY; // Moving player
    playerX = newX;
    playerY = newY;
    map[playerX][playerY] = PLAYER;
}

void getMove() {
    char move;
    printf("Enter your move (WASD): ");
    scanf(" %c", &move);
    int newX = playerX, newY = playerY;

    switch (move) {
        case 'w': newX--; break; // Up
        case 's': newX++; break; // Down
        case 'a': newY--; break; // Left
        case 'd': newY++; break; // Right
        default: printf("Invalid move! Use W (up), A (left), S (down), D (right).\n");
                 return;
    }
    
    movePlayer(newX, newY);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeMap();
    placePlayer();
    placeMonsters();
    placeTreasure();
    
    while (1) {
        printMap();
        getMove();
        usleep(500000); // slows down the loop for better readability
    }

    return 0;
}