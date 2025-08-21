//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of fortunes
#define NUM_FORTUNES 10

// Define the fortunes
const char *fortunes[] = {
    "A beautiful, smart, and loving person will be coming into your life.",
    "A dubious friend may be an enemy in camouflage.",
    "A faithful friend is a strong defense.",
    "A fresh start will put you on your way to greater happiness.",
    "A golden egg of opportunity falls into your lap.",
    "A journey of a thousand miles begins with a single step.",
    "A kind word will keep a friend, a harsh one will drive him away.",
    "A laugh is worth a thousand groans.",
    "A little knowledge is a dangerous thing.",
    "A man is not old until regrets take the place of dreams."
};

// Define the mutex
pthread_mutex_t mutex;

// Define the thread function
void *get_fortune(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Get a random fortune
    int index = rand() % NUM_FORTUNES;
    const char *fortune = fortunes[index];

    // Print the fortune
    printf("%s\n", fortune);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Define the main function
int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the threads
    pthread_t threads[NUM_FORTUNES];
    for (int i = 0; i < NUM_FORTUNES; i++) {
        pthread_create(&threads[i], NULL, get_fortune, NULL);
    }

    // Join the threads
    for (int i = 0; i < NUM_FORTUNES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}