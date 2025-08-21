//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define VILLAGE_SIZE 10
#define NUM_KNIGHTS 5
#define NUM_PEASANTS 8

typedef struct {
    int x, y;
    char symbol;
} Character;

void initializeVillage(char village[VILLAGE_SIZE][VILLAGE_SIZE]) {
    for (int i = 0; i < VILLAGE_SIZE; i++) {
        for (int j = 0; j < VILLAGE_SIZE; j++) {
            village[i][j] = '.';
        }
    }
}

void placeCharacter(char village[VILLAGE_SIZE][VILLAGE_SIZE], Character *character) {
    village[character->x][character->y] = character->symbol;
}

void printVillage(char village[VILLAGE_SIZE][VILLAGE_SIZE]) {
    for (int i = 0; i < VILLAGE_SIZE; i++) {
        for (int j = 0; j < VILLAGE_SIZE; j++) {
            printf("%c ", village[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void moveCharacter(Character *character) {
    int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right

    switch (direction) {
        case 0: // Move up
            if (character->x > 0) character->x--;
            break;
        case 1: // Move down
            if (character->x < VILLAGE_SIZE - 1) character->x++;
            break;
        case 2: // Move left
            if (character->y > 0) character->y--;
            break;
        case 3: // Move right
            if (character->y < VILLAGE_SIZE - 1) character->y++;
            break;
    }
}

int main() {
    char village[VILLAGE_SIZE][VILLAGE_SIZE];
    Character knights[NUM_KNIGHTS];
    Character peasants[NUM_PEASANTS];

    srand(time(NULL));
    
    // Initialize the village
    initializeVillage(village);

    // Initialize knights
    for (int i = 0; i < NUM_KNIGHTS; i++) {
        knights[i].x = rand() % VILLAGE_SIZE;
        knights[i].y = rand() % VILLAGE_SIZE;
        knights[i].symbol = 'K'; // Knight
        placeCharacter(village, &knights[i]);
    }

    // Initialize peasants
    for (int i = 0; i < NUM_PEASANTS; i++) {
        peasants[i].x = rand() % VILLAGE_SIZE;
        peasants[i].y = rand() % VILLAGE_SIZE;
        peasants[i].symbol = 'P'; // Peasant
        placeCharacter(village, &peasants[i]);
    }

    // Simulate traffic movement for a few rounds
    for (int round = 0; round < 20; round++) {
        printf("Round %d:\n", round + 1);
        printVillage(village);

        // Store the current state of the village
        char newVillage[VILLAGE_SIZE][VILLAGE_SIZE];
        initializeVillage(newVillage);
        
        // Move knights
        for (int i = 0; i < NUM_KNIGHTS; i++) {
            moveCharacter(&knights[i]);
            placeCharacter(newVillage, &knights[i]);
        }

        // Move peasants
        for (int i = 0; i < NUM_PEASANTS; i++) {
            moveCharacter(&peasants[i]);
            placeCharacter(newVillage, &peasants[i]);
        }

        // Update village with new positions
        for (int i = 0; i < VILLAGE_SIZE; i++) {
            for (int j = 0; j < VILLAGE_SIZE; j++) {
                if (newVillage[i][j] != '.') {
                    village[i][j] = newVillage[i][j];
                }
            }
        }

        sleep(1); // Pause for a second before the next round
    }

    return 0;
}