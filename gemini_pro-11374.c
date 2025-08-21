//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5

// Thread function
void *fortune_teller(void *arg) {
    // Initialize random number generator
    srand(time(NULL));

    // Generate a random fortune
    int fortune = rand() % 10;

    // Print the fortune
    switch (fortune) {
        case 0:
            printf("Your future is bright.\n");
            break;
        case 1:
            printf("You will have a lot of money.\n");
            break;
        case 2:
            printf("You will find true love.\n");
            break;
        case 3:
            printf("You will have a long and happy life.\n");
            break;
        case 4:
            printf("You will be successful in your career.\n");
            break;
        case 5:
            printf("You will have good health.\n");
            break;
        case 6:
            printf("You will be wise and respected.\n");
            break;
        case 7:
            printf("You will be a good friend.\n");
            break;
        case 8:
            printf("You will be a good person.\n");
            break;
        case 9:
            printf("You will be happy.\n");
            break;
    }

    return NULL;
}

int main() {
    // Create thread pool
    pthread_t threads[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, fortune_teller, NULL);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}