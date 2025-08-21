//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_MONSTERS 5
#define MAX_EVENTS 10
#define MAX_SCARE_LEVEL 10

typedef struct {
    int room_number;
    char* description;
    int num_events;
    int events[MAX_EVENTS];
} room;

typedef struct {
    int monster_number;
    char* name;
    int scare_level;
    int room_number;
} monster;

void print_room(room* r) {
    printf("You are in room %d.\n", r->room_number);
    printf("%s\n", r->description);
}

void print_monster(monster* m) {
    printf("You see a monster named %s.\n", m->name);
    printf("It is scare level %d.\n", m->scare_level);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the rooms
    room rooms[NUM_ROOMS];
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].room_number = i;
        rooms[i].description = "A dark and dusty room.";
        rooms[i].num_events = 0;
    }

    // Create the monsters
    monster monsters[NUM_MONSTERS];
    for (int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].monster_number = i;
        monsters[i].name = "Monster";
        monsters[i].scare_level = rand() % MAX_SCARE_LEVEL;
        monsters[i].room_number = rand() % NUM_ROOMS;
    }

    // Add events to the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < MAX_EVENTS; j++) {
            int event = rand() % 3;
            switch (event) {
                case 0: // Monster appears
                    rooms[i].events[j] = monsters[rand() % NUM_MONSTERS].monster_number;
                    break;
                case 1: // Object falls
                    rooms[i].events[j] = -1;
                    break;
                case 2: // Wind blows
                    rooms[i].events[j] = -2;
                    break;
            }
        }
    }

    // Start the game
    int current_room = 0;
    int scare_level = 0;

    while (scare_level < MAX_SCARE_LEVEL) {
        // Print the current room
        print_room(&rooms[current_room]);

        // Handle the events in the current room
        for (int i = 0; i < rooms[current_room].num_events; i++) {
            int event = rooms[current_room].events[i];
            if (event >= 0) { // Monster appears
                print_monster(&monsters[event]);
                scare_level += monsters[event].scare_level;
            } else if (event == -1) { // Object falls
                printf("An object falls to the ground with a loud crash.\n");
                scare_level += 1;
            } else if (event == -2) { // Wind blows
                printf("A gust of wind blows through the room, making the curtains billow.\n");
                scare_level += 1;
            }
        }

        // Get the player's next move
        char input;
        printf("What do you want to do? (n/s/e/w)\n");
        scanf(" %c", &input);

        // Update the current room
        switch (input) {
            case 'n':
                current_room = (current_room - 1 + NUM_ROOMS) % NUM_ROOMS;
                break;
            case 's':
                current_room = (current_room + 1) % NUM_ROOMS;
                break;
            case 'e':
                current_room = (current_room + 1) % NUM_ROOMS;
                break;
            case 'w':
                current_room = (current_room - 1 + NUM_ROOMS) % NUM_ROOMS;
                break;
        }
    }

    // The player has escaped the haunted house!
    printf("You have escaped the haunted house!\n");

    return 0;
}