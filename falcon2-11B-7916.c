//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the structure for the Hanoi game
struct HanoiGame {
    int numDisks;
    char sourcePole;
    char destPole;
    char auxiliaryPole;
};

// Function to print the current state of the game
void printGameState(struct HanoiGame game) {
    printf("%d disks on pole %c, to be moved to pole %c, using pole %c\n",
           game.numDisks, game.sourcePole, game.destPole, game.auxiliaryPole);
}

// Function to solve the Hanoi game
bool solveHanoi(struct HanoiGame game) {
    // Base case: if there is only one disk to move, just move it
    if (game.numDisks == 1) {
        printf("Moved 1 disk from %c to %c\n", game.sourcePole, game.destPole);
        return true;
    }
    
    // Recursive case: split the problem into two subproblems and solve them
    if (solveHanoi(game) && solveHanoi(game)) {
        printf("Moved %d disks from %c to %c\n", game.numDisks - 1, game.sourcePole, game.destPole);
        return true;
    }
    
    return false;
}

// Function to initialize the game
struct HanoiGame initGame(int numDisks, char sourcePole, char destPole, char auxiliaryPole) {
    struct HanoiGame game = {numDisks, sourcePole, destPole, auxiliaryPole};
    return game;
}

// Main function
int main() {
    int numDisks = 3;
    char sourcePole = 'A';
    char destPole = 'C';
    char auxiliaryPole = 'B';
    struct HanoiGame game = initGame(numDisks, sourcePole, destPole, auxiliaryPole);
    
    printf("Initial state:\n");
    printGameState(game);
    
    if (solveHanoi(game)) {
        printf("Final state:\n");
        printGameState(game);
    } else {
        printf("Failed to solve the game.\n");
    }
    
    return 0;
}