//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KINGDOM_SIZE 100
#define CASTLE_SIZE 10

// Structure to represent a castle
typedef struct {
    char name[50];  // Name of the castle
    int x;        // X coordinate of the castle
    int y;        // Y coordinate of the castle
} Castle;

// Function to initialize the castles
void initCastles(Castle castles[KINGDOM_SIZE][CASTLE_SIZE]) {
    int i, j;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        for (j = 0; j < CASTLE_SIZE; j++) {
            strcpy(castles[i][j].name, "Unnamed Castle");
            castles[i][j].x = i * 10 - 5;
            castles[i][j].y = j * 10 - 5;
        }
    }
}

// Function to search for a castle
Castle* searchCastle(Castle castles[KINGDOM_SIZE][CASTLE_SIZE], int x, int y) {
    int i, j;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        for (j = 0; j < CASTLE_SIZE; j++) {
            if (castles[i][j].x == x && castles[i][j].y == y) {
                return &castles[i][j];
            }
        }
    }
    return NULL;
}

// Function to print the castles
void printCastles(Castle castles[KINGDOM_SIZE][CASTLE_SIZE]) {
    int i, j;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        for (j = 0; j < CASTLE_SIZE; j++) {
            printf("%d, %d: %s\n", i * 10 - 5, j * 10 - 5, castles[i][j].name);
        }
    }
}

int main() {
    Castle castles[KINGDOM_SIZE][CASTLE_SIZE];
    initCastles(castles);

    Castle* foundCastle = searchCastle(castles, 4, 3);
    if (foundCastle != NULL) {
        printf("Found castle at (%d, %d): %s\n", foundCastle->x, foundCastle->y, foundCastle->name);
    } else {
        printf("No castle found\n");
    }

    printCastles(castles);

    return 0;
}