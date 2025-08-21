//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_ROOMS 5
#define MAX_GHOSTS 3
#define MAX_VICTIMS 5

// Room struct
typedef struct Room {
    int room_number;
    char *description;
    int ghost_present;
    pthread_mutex_t room_lock;
} Room;

// Ghost struct
typedef struct Ghost {
    int ghost_id;
    char *name;
} Ghost;

// Victim struct
typedef struct Victim {
    int victim_id;
    int caught;
} Victim;

// Global variables
Room rooms[MAX_ROOMS];
Ghost ghosts[MAX_GHOSTS];
Victim victims[MAX_VICTIMS];

// Function declarations
void *exploreRoom(void *arg);
void *hauntVictim(void *arg);
void setupRooms();
void setupGhosts();
void displayRoomInfo(int room_number);
void enterHauntedHouse();

int main() {
    setupRooms();
    setupGhosts();
    
    // Simulate entering the haunted house
    enterHauntedHouse();

    return 0;
}

void setupRooms() {
    char *room_descriptions[MAX_ROOMS] = {
        "A dark, damp corridor with cobwebs hanging from the ceiling.",
        "A room filled with eerie portraits that seem to follow you.",
        "A creepy kitchen with pots and pans clanging.",
        "A library filled with dusty tomes and spirits.",
        "An attic filled with old toys and whispering sounds."
    };
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].description = room_descriptions[i];
        rooms[i].ghost_present = 0;
        pthread_mutex_init(&rooms[i].room_lock, NULL);
    }
}

void setupGhosts() {
    char *ghost_names[MAX_GHOSTS] = {
        "Wailing Ghost",
        "Shadowy Figure",
        "Whispering Spirit"
    };
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].ghost_id = i + 1;
        ghosts[i].name = ghost_names[i];
    }
}

void displayRoomInfo(int room_number) {
    Room *room = &rooms[room_number - 1];
    printf("You enter room %d:\n", room->room_number);
    printf("%s\n", room->description);
    if (room->ghost_present) {
        printf("Beware! A ghost is present: %s\n", ghosts[room->ghost_present - 1].name);
    } else {
        printf("The room is empty... for now.\n");
    }
}

void *hauntVictim(void *arg) {
    Victim *victim = (Victim *) arg;
    if (rand() % 2) { // 50% chance to be caught by a ghost
        victim->caught = 1;
        printf("Victim %d has been caught by a ghost!\n", victim->victim_id);
    }
    return NULL;
}

void *exploreRoom(void *arg) {
    int room_number = *(int *) arg;
    Room *room = &rooms[room_number - 1];
    
    pthread_mutex_lock(&room->room_lock);
    displayRoomInfo(room_number);
    room->ghost_present = (rand() % MAX_GHOSTS) + 1; // Randomly assign a ghost to this room
    pthread_mutex_unlock(&room->room_lock);

    Victim victim;
    for (int i = 0; i < MAX_VICTIMS; i++) {
        victim.victim_id = i + 1;
        victim.caught = 0;

        pthread_t victim_thread;
        pthread_create(&victim_thread, NULL, hauntVictim, (void *) &victim);
        pthread_join(victim_thread, NULL);
    }
    
    return NULL;
}

void enterHauntedHouse() {
    pthread_t room_threads[MAX_ROOMS];
    int room_numbers[MAX_ROOMS];
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        room_numbers[i] = i + 1;
        pthread_create(&room_threads[i], NULL, exploreRoom, (void *) &room_numbers[i]);
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        pthread_join(room_threads[i], NULL);
    }
    printf("All rooms have been explored. Thanks for visiting the haunted house!\n");
}