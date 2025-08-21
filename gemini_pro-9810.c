//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define NUM_BINGO_NUMBERS 75
#define NUM_BINGO_CARDS 10

typedef struct {
    int numbers[NUM_BINGO_NUMBERS];
    int marked_numbers;
} BingoCard;

typedef struct {
    int number;
    int called;
} BingoNumber;

pthread_mutex_t mutex;
BingoNumber bingo_numbers[NUM_BINGO_NUMBERS];
BingoCard bingo_cards[NUM_BINGO_CARDS];

void *play_bingo(void *arg) {
    int thread_id = *(int *)arg;
    int i, j;

    while (1) {
        pthread_mutex_lock(&mutex);
        if (bingo_numbers[thread_id].called) {
            pthread_mutex_unlock(&mutex);
            continue;
        }

        for (i = 0; i < NUM_BINGO_CARDS; i++) {
            for (j = 0; j < NUM_BINGO_NUMBERS; j++) {
                if (bingo_cards[i].numbers[j] == bingo_numbers[thread_id].number) {
                    bingo_cards[i].marked_numbers++;
                    if (bingo_cards[i].marked_numbers == NUM_BINGO_NUMBERS) {
                        printf("Thread %d wins!\n", thread_id);
                        exit(0);
                    }
                }
            }
        }
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    srand(time(NULL));

    // Initialize the bingo numbers
    for (i = 0; i < NUM_BINGO_NUMBERS; i++) {
        bingo_numbers[i].number = i + 1;
        bingo_numbers[i].called = 0;
    }

    // Initialize the bingo cards
    for (i = 0; i < NUM_BINGO_CARDS; i++) {
        for (j = 0; j < NUM_BINGO_NUMBERS; j++) {
            bingo_cards[i].numbers[j] = rand() % NUM_BINGO_NUMBERS + 1;
        }
        bingo_cards[i].marked_numbers = 0;
    }

    // Create the threads
    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, play_bingo, &thread_ids[i]);
    }

    // Call the bingo numbers
    while (1) {
        int number = rand() % NUM_BINGO_NUMBERS;
        pthread_mutex_lock(&mutex);
        if (!bingo_numbers[number].called) {
            printf("Number %d called!\n", bingo_numbers[number].number);
            bingo_numbers[number].called = 1;
        }
        pthread_mutex_unlock(&mutex);
    }

    // Wait for the threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}