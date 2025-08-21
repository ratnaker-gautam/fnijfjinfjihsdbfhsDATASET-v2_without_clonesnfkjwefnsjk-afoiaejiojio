//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to simulate dice roll
int rollDice() {
    return rand() % 6 + 1;
}

// Function to simulate ladder movement
void moveLadder(int currentPos, int ladderPos) {
    int distance = ladderPos - currentPos;
    if (distance > 0) {
        currentPos += distance;
    }
}

// Function to simulate snake movement
void moveSnake(int currentPos, int snakePos) {
    int distance = snakePos - currentPos;
    if (distance > 0) {
        currentPos -= distance;
    }
}

// Main game loop
void gameLoop() {
    int currentPos = 1;
    int ladderPos = 2;
    int snakePos = 3;
    int diceRoll = rollDice();

    printf("Current position: %d\n", currentPos);
    printf("Ladder position: %d\n", ladderPos);
    printf("Snake position: %d\n\n", snakePos);

    while (currentPos!= 100) {
        switch (diceRoll) {
            case 1:
                moveLadder(currentPos, ladderPos);
                break;
            case 2:
                moveSnake(currentPos, snakePos);
                break;
            case 3:
                diceRoll = rollDice();
                break;
            default:
                printf("Invalid dice roll, try again.\n");
                break;
        }
        printf("Current position: %d\n", currentPos);
        printf("Ladder position: %d\n", ladderPos);
        printf("Snake position: %d\n\n", snakePos);
        diceRoll = rollDice();
    }
    printf("Congratulations! You have reached the end!\n");
}

int main() {
    srand(time(NULL));
    gameLoop();
    return 0;
}