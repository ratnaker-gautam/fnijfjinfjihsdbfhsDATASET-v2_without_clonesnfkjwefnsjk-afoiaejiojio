//Falcon-180B DATASET v1.0 Category: Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define NUM_ROUNDS 10
#define MAX_SCORE 100

int score[NUM_THREADS] = {0};
int round = 0;

void *game(void *arg) {
    int id = *(int *) arg;
    char name[20];
    sprintf(name, "Thread %d", id);
    printf("Thread %s started\n", name);

    for (int i = 0; i < NUM_ROUNDS; i++) {
        score[id] += rand() % 10;
        printf("Thread %s score in round %d: %d\n", name, i+1, score[id]);
        sleep(1);
    }

    printf("Thread %s finished with score %d\n", name, score[id]);
    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, game, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int max_score = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        if (score[i] > max_score) {
            max_score = score[i];
        }
    }

    printf("Game finished. Maximum score: %d\n", max_score);
    return 0;
}