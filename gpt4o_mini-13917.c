//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_ROOMS 5
#define NUM_VISITORS 10

void* exploreRoom(void* arg);
void scareVisitor(int visitor_id, int room_id);

typedef struct {
    int room_id;
    int spookiness_level;
} Room;

Room hauntedRooms[NUM_ROOMS];

int main() {
    pthread_t visitors[NUM_VISITORS];
    srand(time(NULL));

    // Initialize haunted rooms with random spookiness levels
    for (int i = 0; i < NUM_ROOMS; i++) {
        hauntedRooms[i].room_id = i + 1;
        hauntedRooms[i].spookiness_level = rand() % 10 + 1; // spookiness level between 1 and 10
    }

    // Create visitor threads
    for (int i = 0; i < NUM_VISITORS; i++) {
        pthread_create(&visitors[i], NULL, exploreRoom, (void*)(intptr_t)i);
    }

    // Wait for all visitors to finish
    for (int i = 0; i < NUM_VISITORS; i++) {
        pthread_join(visitors[i], NULL);
    }

    printf("All visitors have exited the haunted house!\n");
    return 0;
}

void* exploreRoom(void* arg) {
    int visitor_id = (intptr_t)arg;

    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("Visitor %d enters Room %d (Spookiness Level: %d)\n", visitor_id, hauntedRooms[i].room_id, hauntedRooms[i].spookiness_level);
        sleep(1); // Simulate time spent in the room
        scareVisitor(visitor_id, hauntedRooms[i].room_id);
        printf("Visitor %d exits Room %d\n", visitor_id, hauntedRooms[i].room_id);
    }

    pthread_exit(NULL);
}

void scareVisitor(int visitor_id, int room_id) {
    int scare_chance = rand() % 10 + 1; // Random chance for scare
    if (scare_chance <= hauntedRooms[room_id - 1].spookiness_level) {
        printf("Visitor %d gets scared in Room %d!\n", visitor_id, room_id);
    } else {
        printf("Visitor %d feels safe in Room %d.\n", visitor_id, room_id);
    }
}