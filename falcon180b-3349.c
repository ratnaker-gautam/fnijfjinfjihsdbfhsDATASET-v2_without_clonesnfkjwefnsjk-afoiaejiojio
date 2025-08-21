//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_ROOMS 10
#define NUM_GHOSTS 3

typedef struct {
    int room;
    int scared;
} Player;

typedef struct {
    int room;
    int scaring;
} Ghost;

int rooms[NUM_ROOMS];
int player_room = 0;
int ghost_rooms[NUM_GHOSTS];
int num_ghosts = 0;

void init_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i] = i;
    }
}

void shuffle_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        int j = rand() % NUM_ROOMS;
        int temp = rooms[i];
        rooms[i] = rooms[j];
        rooms[j] = temp;
    }
}

void init_ghosts() {
    srand(time(NULL));
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghost_rooms[i] = rand() % NUM_ROOMS;
        num_ghosts++;
    }
}

void *ghost_thread(void *arg) {
    int id = *(int *) arg;
    while (1) {
        sleep(1);
        if (rooms[player_room] == ghost_rooms[id]) {
            printf("Ghost %d scared the player!\n", id);
            player_room = rand() % NUM_ROOMS;
        } else {
            printf("Ghost %d is moving to room %d...\n", id, ghost_rooms[id]);
            ghost_rooms[id] = rand() % NUM_ROOMS;
        }
    }
}

int main() {
    init_rooms();
    shuffle_rooms();
    init_ghosts();

    pthread_t threads[NUM_GHOSTS];
    int ids[NUM_GHOSTS];

    for (int i = 0; i < NUM_GHOSTS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, ghost_thread, &ids[i]);
    }

    while (1) {
        printf("Player is in room %d.\n", player_room);
        sleep(1);
    }

    return 0;
}