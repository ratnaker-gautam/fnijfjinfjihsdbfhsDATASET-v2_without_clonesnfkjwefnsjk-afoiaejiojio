//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

static volatile int rolls[6];
static volatile int running;

static void handle_sigint(int signo) {
    running = 0;
}

static void *roller(void *arg) {
    while (running) {
        usleep(rand() % 1000000);
        int roll = rand() % 6;
        rolls[roll]++;
    }
    return NULL;
}

int main(void) {
    srand(time(NULL));

    running = 1;
    pthread_t threads[4];
    for (int i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, roller, NULL);
    }

    signal(SIGINT, handle_sigint);

    while (running) {
        int total = 0;
        for (int i = 0; i < 6; i++) {
            total += rolls[i];
        }

        printf("Total rolls: %d\n", total);
        for (int i = 0; i < 6; i++) {
            printf("Rolls for %d: %d\n", i + 1, rolls[i]);
        }
        printf("\n");

        sleep(1);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}