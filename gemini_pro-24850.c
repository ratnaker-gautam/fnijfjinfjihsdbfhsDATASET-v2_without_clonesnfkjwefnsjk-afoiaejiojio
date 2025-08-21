//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_TOWERS 3
#define NUM_DISKS 5

typedef struct {
    int num_disks;
    int *disks;
    pthread_mutex_t lock;
} tower_t;

tower_t towers[NUM_TOWERS];

void init_towers() {
    for (int i = 0; i < NUM_TOWERS; i++) {
        towers[i].num_disks = 0;
        towers[i].disks = malloc(sizeof(int) * NUM_DISKS);
        pthread_mutex_init(&towers[i].lock, NULL);
    }
}

void destroy_towers() {
    for (int i = 0; i < NUM_TOWERS; i++) {
        free(towers[i].disks);
        pthread_mutex_destroy(&towers[i].lock);
    }
}

void move_disk(int from, int to) {
    pthread_mutex_lock(&towers[from].lock);
    pthread_mutex_lock(&towers[to].lock);

    int disk = towers[from].disks[towers[from].num_disks - 1];
    towers[from].num_disks--;
    towers[to].disks[towers[to].num_disks++] = disk;

    pthread_mutex_unlock(&towers[to].lock);
    pthread_mutex_unlock(&towers[from].lock);
}

void *player_thread(void *arg) {
    int player_id = *(int *)arg;

    while (1) {
        int from, to;
        printf("Player %d, enter the source and destination towers (1-%d): ", player_id, NUM_TOWERS);
        scanf("%d %d", &from, &to);

        if (from < 1 || from > NUM_TOWERS || to < 1 || to > NUM_TOWERS) {
            printf("Invalid towers. Please enter valid numbers.\n");
            continue;
        }

        if (towers[from].num_disks == 0) {
            printf("Source tower is empty. Please choose a non-empty tower.\n");
            continue;
        }

        if (towers[to].num_disks > 0 && towers[to].disks[towers[to].num_disks - 1] < towers[from].disks[towers[from].num_disks - 1]) {
            printf("Destination tower contains a smaller disk. Please choose a valid destination tower.\n");
            continue;
        }

        move_disk(from - 1, to - 1);
    }

    return NULL;
}

int main() {
    init_towers();

    // Create player threads
    pthread_t players[2];
    int player_ids[2] = {1, 2};

    for (int i = 0; i < 2; i++) {
        pthread_create(&players[i], NULL, player_thread, &player_ids[i]);
    }

    // Join player threads
    for (int i = 0; i < 2; i++) {
        pthread_join(players[i], NULL);
    }

    destroy_towers();

    return 0;
}