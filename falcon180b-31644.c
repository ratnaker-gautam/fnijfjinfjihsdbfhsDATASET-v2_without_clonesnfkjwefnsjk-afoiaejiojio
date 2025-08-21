//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of knights at the round table
#define NUM_KNIGHTS 12

// Define the number of quests each knight must complete
#define NUM_QUESTS 3

// Define the structure for each knight
typedef struct {
    char name[20];
    int quests_completed;
} Knight;

// Define the function for each knight's quest
void *knight_quest(void *arg) {
    Knight *knight = (Knight *) arg;
    printf("Sir %s embarks on a quest!\n", knight->name);
    sleep(1);
    printf("Sir %s has completed a quest!\n", knight->name);
    knight->quests_completed++;
    if (knight->quests_completed == NUM_QUESTS) {
        printf("Sir %s has completed all quests and returns to the round table.\n", knight->name);
    }
    return NULL;
}

// Define the main function for the program
int main() {
    // Create an array of knights
    Knight knights[NUM_KNIGHTS];

    // Initialize the knights
    for (int i = 0; i < NUM_KNIGHTS; i++) {
        sprintf(knights[i].name, "Sir %d", i + 1);
        knights[i].quests_completed = 0;
    }

    // Create threads for each knight
    pthread_t threads[NUM_KNIGHTS];
    for (int i = 0; i < NUM_KNIGHTS; i++) {
        pthread_create(&threads[i], NULL, knight_quest, &knights[i]);
    }

    // Wait for all knights to complete their quests
    for (int i = 0; i < NUM_KNIGHTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}