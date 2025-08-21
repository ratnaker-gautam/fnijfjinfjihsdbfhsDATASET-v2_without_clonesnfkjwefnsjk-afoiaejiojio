//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_ROOMS 5
#define NUM_GHOSTS 3
#define NUM_TREASURES 5

typedef struct {
    int id;
    int is_found;
} Treasure;

typedef struct {
    int id;
    int is_ghost;
    int room_id;
} Ghost;

Treasure treasures[NUM_TREASURES];
Ghost ghosts[NUM_GHOSTS];
pthread_mutex_t room_lock;

void* explorer(void* arg) {
    int room_id = *(int*)arg;

    // Simulating exploration
    printf("Explorer entered room %d...\n", room_id);
    sleep(rand() % 3 + 1);

    // Check for treasures
    for (int i = 0; i < NUM_TREASURES; i++) {
        if (treasures[i].is_found == 0 && rand() % 2 == 0) {
            pthread_mutex_lock(&room_lock);
            treasures[i].is_found = 1;
            printf("Explorer found treasure %d in room %d!\n", treasures[i].id, room_id);
            pthread_mutex_unlock(&room_lock);
            break;
        }
    }

    // Check for ghosts
    for (int i = 0; i < NUM_GHOSTS; i++) {
        if (ghosts[i].room_id == room_id && ghosts[i].is_ghost) {
            printf("A ghost appeared in room %d! Explorer flees!\n", room_id);
            break;
        }
    }

    return NULL;
}

void* ghost_generator(void* arg) {
    while (1) {
        int rand_room = rand() % NUM_ROOMS;
        sleep(rand() % 5 + 2);

        pthread_mutex_lock(&room_lock);
        printf("A ghost has spawned in room %d!\n", rand_room);
        ghosts[rand() % NUM_GHOSTS].room_id = rand_room;
        pthread_mutex_unlock(&room_lock);
    }
    return NULL;
}

void initialize_game() {
    for (int i = 0; i < NUM_TREASURES; i++) {
        treasures[i].id = i;
        treasures[i].is_found = 0;
    }

    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].id = i;
        ghosts[i].is_ghost = 1;
        ghosts[i].room_id = -1; // No room
    }
}

int main() {
    srand(time(NULL));
    pthread_t explorer_thread[NUM_ROOMS];
    pthread_t ghost_thread;
    int room_ids[NUM_ROOMS];

    pthread_mutex_init(&room_lock, NULL);
    
    initialize_game();

    // Create ghost generator thread
    pthread_create(&ghost_thread, NULL, ghost_generator, NULL);

    // Create explorer threads for each room
    for (int i = 0; i < NUM_ROOMS; i++) {
        room_ids[i] = i;
        pthread_create(&explorer_thread[i], NULL, explorer, (void*)&room_ids[i]);
    }

    // Join explorer threads
    for (int i = 0; i < NUM_ROOMS; i++) {
        pthread_join(explorer_thread[i], NULL);
    }

    // Clean up
    pthread_cancel(ghost_thread);
    pthread_mutex_destroy(&room_lock);

    printf("Exploration complete!\n");
    return 0;
}