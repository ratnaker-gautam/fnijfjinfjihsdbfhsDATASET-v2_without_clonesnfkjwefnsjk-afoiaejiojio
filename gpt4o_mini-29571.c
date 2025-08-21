//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_DICE 5
#define ROLLS 10

// Struct to hold information for each die
typedef struct {
    int dieNumber;
    int rollResult;
} Die;

// Function to roll a single die
void* rollDie(void* arg) {
    Die* die = (Die*)arg;
    
    // Simulating asynchronous work with a sleep
    usleep(rand() % 100000);  // Sleep for a random time up to 100ms

    // Roll the die (1 to 6)
    die->rollResult = (rand() % 6) + 1;

    printf("Die %d rolled: %d\n", die->dieNumber, die->rollResult);

    pthread_exit(NULL);
}

// Function to roll multiple dice asynchronously
void rollDice() {
    pthread_t threads[NUM_DICE];
    Die dice[NUM_DICE];
    
    // Seed for random number generation
    srand(time(NULL));

    printf("Rolling %d dice asynchronously:\n", NUM_DICE);
    
    // Create threads to roll dice
    for (int i = 0; i < NUM_DICE; i++) {
        dice[i].dieNumber = i + 1;
        pthread_create(&threads[i], NULL, rollDie, (void*)&dice[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_DICE; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All dice rolled. Results:\n");
    for (int i = 0; i < NUM_DICE; i++) {
        printf("Die %d: %d\n", dice[i].dieNumber, dice[i].rollResult);
    }
}

// Function to simulate multiple rounds of rolling dice
void rollMultipleRounds() {
    for (int i = 0; i < ROLLS; i++) {
        printf("\nRound %d:\n", i + 1);
        rollDice();
        printf("\n");
        // Sleep between rounds
        sleep(1);  // Sleep 1 second between rounds
    }
}

int main() {
    rollMultipleRounds();

    printf("Dice rolling simulation complete.\n");
    return 0;
}