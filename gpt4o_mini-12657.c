//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_WARRIORS 5

// The grand castle where our knights gather
typedef struct {
    int id;
    pthread_t thread;
    pthread_mutex_t *mutex;
} knight_t;

// The shield of valor, protecting the resources
pthread_mutex_t shield;

// The storied quest for glory, the knights embark upon
void* epic_quest(void* arg) {
    knight_t *knight = (knight_t*) arg;

    printf("Knight %d, of the Luminous Order, dons armor and sets forth on a quest!\n", knight->id);

    // Strive for a chance to wield the sword of might
    pthread_mutex_lock(knight->mutex);
    printf("Knight %d has discovered a sacred treasure!\n", knight->id);
    sleep(1);  // Simulate the time spent obtaining the treasure
    printf("Knight %d has claimed the treasure with valor!\n", knight->id);
    pthread_mutex_unlock(knight->mutex);

    printf("Knight %d's quest ends in glory!\n", knight->id);
    return NULL;
}

// The castle of threading operations
int main() {
    printf("In the year of our Lord, the brave knights gather at the grand castle...\n\n");
    
    // Initialize the shield of valor
    if (pthread_mutex_init(&shield, NULL) != 0) {
        printf("Failed to create the shield of valor!\n");
        return 1;
    }

    knight_t knights[NUM_WARRIORS];

    // Dispatching warriors to the field of battle
    for (int i = 0; i < NUM_WARRIORS; i++) {
        knights[i].id = i + 1;
        knights[i].mutex = &shield;
        if (pthread_create(&knights[i].thread, NULL, epic_quest, (void*) &knights[i]) != 0) {
            printf("Failed to dispatch knight %d!\n", knights[i].id);
            return 1;
        }
    }

    // Awaiting the return of gallant knights
    for (int i = 0; i < NUM_WARRIORS; i++) {
        pthread_join(knights[i].thread, NULL);
    }

    // The shield of valor may now rest
    pthread_mutex_destroy(&shield);
    printf("\nThe knights have returned, tales of valor, tales of honor!\nThe castle stands tall, for glory has prevailed!\n");

    return 0;
}