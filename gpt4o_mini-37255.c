//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define GARDEN_SIZE 10
#define EMPTY ' '
#define ROCK 'X'
#define SNAIL 'O'
#define EXIT 'E'

typedef struct {
    int x;
    int y;
} Position;

char garden[GARDEN_SIZE][GARDEN_SIZE];
Position snailPosition;

void initializeGarden() {
    for (int i = 0; i < GARDEN_SIZE; i++) {
        for (int j = 0; j < GARDEN_SIZE; j++) {
            garden[i][j] = EMPTY;
        }
    }
    // Place some rocks
    srand(42);
    for (int i = 0; i < 20; i++) {
        int x = rand() % GARDEN_SIZE;
        int y = rand() % GARDEN_SIZE;
        if (garden[x][y] == EMPTY) {
            garden[x][y] = ROCK;
        }
    }
    // Place exit
    garden[GARDEN_SIZE - 1][GARDEN_SIZE - 1] = EXIT;

    // Initialize snail starting position
    snailPosition.x = 0;
    snailPosition.y = 0;
    garden[snailPosition.x][snailPosition.y] = SNAIL;
}

void printGarden() {
    printf("\nCurrent state of the garden:\n");
    for (int i = 0; i < GARDEN_SIZE; i++) {
        for (int j = 0; j < GARDEN_SIZE; j++) {
            printf("%c ", garden[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(int newX, int newY) {
    return (newX >= 0 && newX < GARDEN_SIZE && newY >= 0 && newY < GARDEN_SIZE &&
            garden[newX][newY] != ROCK);
}

void moveSnail(int newX, int newY) {
    if (isMoveValid(newX, newY)) {
        garden[snailPosition.x][snailPosition.y] = EMPTY; // Clear old position
        snailPosition.x = newX;
        snailPosition.y = newY;
        garden[snailPosition.x][snailPosition.y] = SNAIL; // Update new position
    } else {
        printf("Sluggish Snail says: \"No way, I'm not moving there!\" \n");
    }
}

void findExit(Position pos) {
    if (pos.x == GARDEN_SIZE - 1 && pos.y == GARDEN_SIZE - 1) {
        printf("Snail has found the EXIT! Snail party starts now. 🎉\n");
        return;
    }
    // Snail moves in a silly, snail-like manner
    if (isMoveValid(pos.x + 1, pos.y)) {
        moveSnail(pos.x + 1, pos.y);
        printf("Snail slimes over to (%d, %d)\n", pos.x + 1, pos.y);
        findExit(snailPosition);
    }
    if (isMoveValid(pos.x, pos.y + 1)) {
        moveSnail(pos.x, pos.y + 1);
        printf("Snail ooze-surfs to (%d, %d)\n", pos.x, pos.y + 1);
        findExit(snailPosition);
    }
    // Backtrack if no valid moves found
    if (pos.x > 0 && isMoveValid(pos.x - 1, pos.y)) {
        moveSnail(pos.x - 1, pos.y);
        printf("Oh no! Back to (%d, %d) to try again.\n", pos.x - 1, pos.y);
        findExit(snailPosition);
    }
    
    if (pos.y > 0 && isMoveValid(pos.x, pos.y - 1)) {
        moveSnail(pos.x, pos.y - 1);
        printf("Oh snails! Let’s backtrack to (%d, %d).\n", pos.x, pos.y - 1);
        findExit(snailPosition);
    }
}

int main() {
    printf("Welcome to Snail's Epic Garden Adventure!\n");
    printf("Snail needs to find the exit before dinnertime!\n");
    
    initializeGarden();
    printGarden();
    
    findExit(snailPosition);

    return 0;
}