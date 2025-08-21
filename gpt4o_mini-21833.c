//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_STARS 50

// Structure to hold data for each thread
typedef struct {
    int id;
    int num_stars;
} ThreadData;

// Create a beautiful star pattern
void draw_stars(int num_stars) {
    for (int i = 0; i < num_stars; i++) {
        printf("*");
        usleep(50000); // Sleep for 50ms to control drawing speed
    }
    printf("\n");
}

// The function that each thread will run
void* create_star_pattern(void* thread_data) {
    ThreadData* data = (ThreadData*) thread_data;
    
    printf("Thread %d is painting the sky with stars... \n", data->id);
    draw_stars(data->num_stars);
    
    printf("Thread %d has finished painting.\n", data->id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    printf("Welcome to the Starry Night Show! 🌌\n");

    // Create threads to draw stars
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].num_stars = (rand() % (MAX_STARS - 10)) + 10; // Random stars between 10 and MAX_STARS
        
        if (pthread_create(&threads[i], NULL, create_star_pattern, (void*)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("All threads have finished. Thank you for enjoying the Starry Night Show! 🌠\n");
    return 0;
}