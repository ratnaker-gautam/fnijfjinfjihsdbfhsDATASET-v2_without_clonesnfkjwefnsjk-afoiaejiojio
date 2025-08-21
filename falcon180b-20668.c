//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_MEMORY 1000000

int player_count = 0;
int player_memories[MAX_PLAYERS];
int shared_memory = MAX_MEMORY;

sem_t mutex;
sem_t shared_mem_mutex;

void init() {
    sem_init(&mutex, 0, 1);
    sem_init(&shared_mem_mutex, 0, 1);
}

void player_join(int id) {
    sem_wait(&mutex);
    player_count++;
    player_memories[id] = shared_memory / player_count;
    shared_memory -= player_memories[id];
    printf("Player %d joined with %d units of memory\n", id, player_memories[id]);
    sem_post(&mutex);
}

void player_leave(int id) {
    sem_wait(&mutex);
    player_count--;
    shared_memory += player_memories[id];
    printf("Player %d left with %d units of memory\n", id, player_memories[id]);
    sem_post(&mutex);
}

void* player_thread(void* arg) {
    int id = *(int*)arg;
    int memory_usage = player_memories[id];
    int interval = memory_usage / 10;

    while(1) {
        sem_wait(&shared_mem_mutex);
        shared_memory -= interval;
        printf("Player %d used %d units of memory\n", id, interval);
        player_memories[id] -= interval;
        sem_post(&shared_mem_mutex);

        sleep(1);
    }

    return NULL;
}

int main() {
    init();

    int player_ids[MAX_PLAYERS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    pthread_t threads[MAX_PLAYERS];

    for(int i=0; i<MAX_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, player_thread, &player_ids[i]);
    }

    while(1) {
        sleep(1);
    }

    return 0;
}