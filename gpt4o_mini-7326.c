//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_SIZE 10
#define TREASURE '#'
#define OBSTACLE 'X'
#define EMPTY '.'
#define PLAYER 'P'

typedef struct {
    int x;
    int y;
} Position;

void initializeMap(char map[MAP_SIZE][MAP_SIZE], Position *playerPos, int *treasureCount) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (rand() % 10 < 3) { // 30% chance of treasure
                map[i][j] = TREASURE;
                (*treasureCount)++;
            } else if (rand() % 10 < 2) { // 20% chance of obstacle
                map[i][j] = OBSTACLE;
            } else {
                map[i][j] = EMPTY;
            }
        }
    }
    playerPos->x = MAP_SIZE / 2;
    playerPos->y = MAP_SIZE / 2;
    map[playerPos->x][playerPos->y] = PLAYER;
}

void printMap(char map[MAP_SIZE][MAP_SIZE]) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(char map[MAP_SIZE][MAP_SIZE], Position *playerPos, char direction) {
    map[playerPos->x][playerPos->y] = EMPTY; // Clear current player position
    int newX = playerPos->x;
    int newY = playerPos->y;
    
    switch (direction) {
        case 'w': newX--; break; // Move up
        case 's': newX++; break; // Move down
        case 'a': newY--; break; // Move left
        case 'd': newY++; break; // Move right
        default: printf("Invalid move. Use w, a, s, d to move.\n"); break;
    }

    // Check boundaries and obstacles
    if (newX >= 0 && newX < MAP_SIZE && newY >= 0 && newY < MAP_SIZE) {
        if (map[newX][newY] == OBSTACLE) {
            printf("Oh no! You've hit an obstacle!\n");
            printf("Try another path.\n");
        } else {
            // Move to new position
            playerPos->x = newX;
            playerPos->y = newY;
            if (map[playerPos->x][playerPos->y] == TREASURE) {
                printf("You found a treasure!\n");
            }
        }
    } else {
        printf("You cannot move out of bounds.\n");
    }
    map[playerPos->x][playerPos->y] = PLAYER; // Set new player position
}

int main() {
    char map[MAP_SIZE][MAP_SIZE];
    Position playerPos;
    int totalTreasures = 0, treasuresFound = 0;

    srand(time(NULL));
    initializeMap(map, &playerPos, &totalTreasures);

    printf("Welcome to Calm Seas Adventure!\n");
    printf("Explore the seas and find treasures while avoiding obstacles.\n");
    printf("Move using 'w' (up), 'a' (left), 's' (down), 'd' (right).\n");
    printf("Collect all treasures to win!\n\n");

    while (treasuresFound < totalTreasures) {
        printMap(map);
        char move;
        printf("Enter your move: ");
        scanf(" %c", &move);
        movePlayer(map, &playerPos, move);
        if (map[playerPos.x][playerPos.y] == TREASURE) {
            treasuresFound++;
            map[playerPos.x][playerPos.y] = EMPTY; // Mark treasure as collected
            printf("You have found %d out of %d treasures!\n\n", treasuresFound, totalTreasures);
        }
    }

    printf("Congratulations! You have found all treasures in the Calm Seas Adventure!\n");
    return 0;
}