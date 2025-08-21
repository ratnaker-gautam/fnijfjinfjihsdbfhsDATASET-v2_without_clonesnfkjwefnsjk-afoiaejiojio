//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define NUM_DICE 6
#define NUM_ROLLS 10000

int dice[NUM_THREADS][NUM_DICE];
int rolls[NUM_THREADS][NUM_DICE];
int max_rolls[NUM_THREADS][NUM_DICE];
int min_rolls[NUM_THREADS][NUM_DICE];

void *roll_dice(void *arg) {
    int thread_id = *(int *) arg;
    int i, j;

    for (i = 0; i < NUM_DICE; i++) {
        for (j = 0; j < NUM_ROLLS; j++) {
            dice[thread_id][i] = rand() % 6 + 1;
            rolls[thread_id][i]++;

            if (j == 0) {
                max_rolls[thread_id][i] = dice[thread_id][i];
                min_rolls[thread_id][i] = dice[thread_id][i];
            } else {
                if (dice[thread_id][i] > max_rolls[thread_id][i]) {
                    max_rolls[thread_id][i] = dice[thread_id][i];
                }
                if (dice[thread_id][i] < min_rolls[thread_id][i]) {
                    min_rolls[thread_id][i] = dice[thread_id][i];
                }
            }
        }
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, roll_dice, &thread_ids[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Thread %d rolled the following dice:\n", 0);
    for (i = 0; i < NUM_DICE; i++) {
        printf("Dice %d: Max roll = %d, Min roll = %d\n", i + 1, max_rolls[0][i], min_rolls[0][i]);
    }

    return 0;
}