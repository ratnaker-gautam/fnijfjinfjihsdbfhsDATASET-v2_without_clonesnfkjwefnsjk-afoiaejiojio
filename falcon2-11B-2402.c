//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 10
#define MAX_MONSTERS 5

void *spawn_monster(void *arg) {
    int monster = rand() % MAX_MONSTERS;
    printf("Spawning monster %d at second %d\n", monster, *(int*)arg);
    pthread_exit(NULL);
}

void *monster_attack(void *arg) {
    int monster = rand() % MAX_MONSTERS;
    printf("Monster %d attacked at second %d\n", monster, *(int*)arg);
    pthread_exit(NULL);
}

void *clean_up_haunted_house(void *arg) {
    printf("Cleaning up haunted house at second %d\n", *(int*)arg);
    pthread_exit(NULL);
}

void run_haunted_house() {
    int seconds = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_t thread[NUM_THREADS];
        for (int j = 0; j < NUM_THREADS; j++) {
            pthread_create(&thread[j], NULL, spawn_monster, &seconds);
            pthread_create(&thread[j+1], NULL, monster_attack, &seconds);
            pthread_create(&thread[j+2], NULL, clean_up_haunted_house, &seconds);
        }
        for (int j = 0; j < NUM_THREADS; j++) {
            pthread_join(thread[j], NULL);
        }
    }
}

void init_haunted_house() {
    printf("Initializing haunted house\n");
}

void start() {
    srand(time(NULL));
    init_haunted_house();
    run_haunted_house();
}

void end() {
    printf("Exiting haunted house simulator\n");
}

int main() {
    start();
    return 0;
}