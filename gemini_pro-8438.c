//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect the shared variable
pthread_mutex_t mutex;

// Shared variable to store the total number of ratings
int total_ratings = 0;

// Function to get a random rating from 1 to 5
int get_random_rating() {
    return (rand() % 5) + 1;
}

// Function to add a rating to the shared total
void *add_rating(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Get a random rating
    int rating = get_random_rating();

    // Add the rating to the total
    total_ratings += rating;

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of threads
    pthread_t threads[100];

    // Start the threads
    for (int i = 0; i < 100; i++) {
        pthread_create(&threads[i], NULL, add_rating, NULL);
    }

    // Join the threads
    for (int i = 0; i < 100; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Calculate the average rating
    float average_rating = (float)total_ratings / 100;

    // Print the average rating
    printf("The average rating is: %.2f\n", average_rating);

    return 0;
}