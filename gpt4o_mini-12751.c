//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_TURTLES 5

// Structure for a Turtle
typedef struct {
    int id;
    int distance;
    pthread_mutex_t *lock;
} Turtle;

// Fun function: Turtles race
void *race(void *arg) {
    Turtle *turtle = (Turtle *)arg;
    while (turtle->distance < 100) {
        int speed = rand() % 5 + 1; // Speed between 1 and 5
        pthread_mutex_lock(turtle->lock); // Lock for the turtle

        turtle->distance += speed; // Update distance
        printf("Turtle #%d is at distance %d\n", turtle->id, turtle->distance);
        
        pthread_mutex_unlock(turtle->lock); // Unlock for the turtle
        sleep(1); // Sleep to simulate time passing
    }
    printf("Turtle #%d has crossed the finish line!\n", turtle->id);
    return NULL;
}

// Main function
int main() {
    pthread_t threads[NUM_TURTLES];
    Turtle turtles[NUM_TURTLES];
    pthread_mutex_t locks[NUM_TURTLES];
    
    srand(time(NULL));

    // Initialize the turtles and their locks
    for (int i = 0; i < NUM_TURTLES; i++) {
        turtles[i].id = i + 1;
        turtles[i].distance = 0;
        turtles[i].lock = &locks[i];
        pthread_mutex_init(&locks[i], NULL);
    }

    // Start the race by creating threads
    for (int i = 0; i < NUM_TURTLES; i++) {
        if (pthread_create(&threads[i], NULL, race, &turtles[i]) != 0) {
            fprintf(stderr, "Error creating thread for Turtle #%d\n", turtles[i].id);
            return 1;
        }
    }

    // Wait for all turtles to finish the race
    for (int i = 0; i < NUM_TURTLES; i++) {
        pthread_join(threads[i], NULL);
        pthread_mutex_destroy(&locks[i]); // Clean up locks
    }

    printf("All turtles are done racing! Quack quack, they will have a feast!\n");
    
    return 0;
}