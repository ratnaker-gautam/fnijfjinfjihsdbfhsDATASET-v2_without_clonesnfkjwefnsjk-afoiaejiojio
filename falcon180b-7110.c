//Falcon-180B DATASET v1.0 Category: Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 10
#define NUM_ROUNDS 10
#define MAX_SCORE 100
#define MIN_SCORE 0

typedef struct {
    int id;
    int score;
} ThreadData;

void *threadFunc(void *arg) {
    ThreadData *data = arg;
    int id = data->id;
    int score = data->score;

    srand(time(NULL) + id);

    for (int i = 0; i < NUM_ROUNDS; i++) {
        int roll = rand() % 6 + 1;
        score += roll;
        printf("Thread %d rolled %d, score is now %d\n", id, roll, score);
        usleep(100000);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].score = rand() % (MAX_SCORE - MIN_SCORE) + MIN_SCORE;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, threadFunc, &data[i]);
        printf("Thread %d started\n", i + 1);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread %d finished with score %d\n", i + 1, data[i].score);
    }

    return 0;
}