//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_ROOMS 10
#define MAX_EXITS 4

typedef struct {
    char* name;
    char* description;
    int exits[MAX_EXITS];
} room_t;

room_t rooms[MAX_ROOMS];

int current_room = 0;

pthread_t input_thread;

void* input_thread_routine(void* arg) {
    char input[1024];
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "quit\n") == 0) {
            exit(0);
        } else if (strcmp(input, "look\n") == 0) {
            printf("%s\n", rooms[current_room].description);
        } else if (strcmp(input, "north\n") == 0) {
            if (rooms[current_room].exits[0] != -1) {
                current_room = rooms[current_room].exits[0];
            }
        } else if (strcmp(input, "south\n") == 0) {
            if (rooms[current_room].exits[1] != -1) {
                current_room = rooms[current_room].exits[1];
            }
        } else if (strcmp(input, "east\n") == 0) {
            if (rooms[current_room].exits[2] != -1) {
                current_room = rooms[current_room].exits[2];
            }
        } else if (strcmp(input, "west\n") == 0) {
            if (rooms[current_room].exits[3] != -1) {
                current_room = rooms[current_room].exits[3];
            }
        }
    }
    return NULL;
}

int main() {
    // Initialize the rooms
    rooms[0] = (room_t) { .name = "The Foyer", .description = "You are in a small foyer with a door to the north.", .exits = { 1, -1, -1, -1 } };
    rooms[1] = (room_t) { .name = "The Living Room", .description = "You are in a large living room with a fireplace to the north and a door to the south.", .exits = { 0, 2, -1, -1 } };
    rooms[2] = (room_t) { .name = "The Dining Room", .description = "You are in a large dining room with a table and chairs in the center.", .exits = { 1, 3, -1, -1 } };
    rooms[3] = (room_t) { .name = "The Kitchen", .description = "You are in a small kitchen with a stove, oven, and refrigerator.", .exits = { 2, -1, -1, -1 } };

    // Create the input thread
    pthread_create(&input_thread, NULL, input_thread_routine, NULL);

    // Main game loop
    while (1) {
        // Print the current room
        printf("%s\n", rooms[current_room].name);
        printf("%s\n", rooms[current_room].description);

        // Sleep for a bit to give the input thread time to run
        usleep(100000);
    }

    // Join the input thread
    pthread_join(input_thread, NULL);

    return 0;
}