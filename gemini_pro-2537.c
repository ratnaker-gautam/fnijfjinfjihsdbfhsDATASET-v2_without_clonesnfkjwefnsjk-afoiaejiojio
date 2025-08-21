//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10

typedef struct Room {
    char* name;
    char* description;
    int num_exits;
    int* exits;
} Room;

Room rooms[MAX_ROOMS];
int num_rooms = 0;

void add_room(char* name, char* description, int num_exits, int* exits) {
    rooms[num_rooms].name = strdup(name);
    rooms[num_rooms].description = strdup(description);
    rooms[num_rooms].num_exits = num_exits;
    rooms[num_rooms].exits = malloc(sizeof(int) * num_exits);
    memcpy(rooms[num_rooms].exits, exits, sizeof(int) * num_exits);
    num_rooms++;
}

void print_room(int room_index) {
    Room room = rooms[room_index];
    printf("You are in the %s.\n", room.name);
    printf("%s\n", room.description);
    printf("Exits:");
    for (int i = 0; i < room.num_exits; i++) {
        printf(" %s", rooms[room.exits[i]].name);
    }
    printf("\n");
}

int main() {
    // Create the rooms.
    int kitchen_exits[] = {1};
    add_room("Kitchen", "A small kitchen with a stove, oven, and refrigerator.", 1, kitchen_exits);
    int living_room_exits[] = {0, 2};
    add_room("Living Room", "A cozy living room with a couch, TV, and fireplace.", 2, living_room_exits);
    int bedroom_exits[] = {1, 3};
    add_room("Bedroom", "A bedroom with a bed, dresser, and nightstand.", 2, bedroom_exits);
    int bathroom_exits[] = {2};
    add_room("Bathroom", "A bathroom with a sink, toilet, and shower.", 1, bathroom_exits);

    // Start the game in the kitchen.
    int current_room = 0;

    // Main game loop.
    while (1) {
        print_room(current_room);

        // Get the player's input.
        char input[100];
        printf("> ");
        fgets(input, 100, stdin);

        // Parse the input.
        char* command = strtok(input, " ");
        char* argument = strtok(NULL, " ");

        // Execute the command.
        if (strcmp(command, "go") == 0) {
            // Try to move to the specified room.
            int new_room = atoi(argument);
            if (new_room < 0 || new_room >= num_rooms) {
                printf("Invalid room number.\n");
            } else {
                current_room = new_room;
            }
        } else if (strcmp(command, "quit") == 0) {
            // Quit the game.
            break;
        } else {
            // Invalid command.
            printf("Invalid command.\n");
        }
    }

    // Free the memory allocated for the rooms.
    for (int i = 0; i < num_rooms; i++) {
        free(rooms[i].name);
        free(rooms[i].description);
        free(rooms[i].exits);
    }

    return 0;
}