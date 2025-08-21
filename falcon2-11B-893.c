//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_EXITS 5
#define MAX_OBJECTS 10

typedef struct {
    int room;
    char name[50];
} Room;

typedef struct {
    int exit;
    char name[50];
} Exit;

typedef struct {
    int object;
    char name[50];
} Object;

int main() {
    // Create rooms
    Room rooms[MAX_ROOMS];
    memset(rooms, 0, sizeof(Room) * MAX_ROOMS);
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room = i;
        sprintf(rooms[i].name, "Room %d", i);
    }

    // Create exits
    Exit exits[MAX_EXITS];
    memset(exits, 0, sizeof(Exit) * MAX_EXITS);
    for (int i = 0; i < MAX_EXITS; i++) {
        exits[i].exit = i;
        sprintf(exits[i].name, "Exit %d", i);
    }

    // Create objects
    Object objects[MAX_OBJECTS];
    memset(objects, 0, sizeof(Object) * MAX_OBJECTS);
    for (int i = 0; i < MAX_OBJECTS; i++) {
        objects[i].object = i;
        sprintf(objects[i].name, "Object %d", i);
    }

    // Generate random room and exit connections
    int connections[MAX_ROOMS][MAX_EXITS];
    memset(connections, 0, sizeof(int) * MAX_ROOMS * MAX_EXITS);
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < MAX_EXITS; j++) {
            if (rand() % 2) {
                connections[i][j] = 1;
            }
        }
    }

    // Print room connections
    printf("Room Connections:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < MAX_EXITS; j++) {
            if (connections[i][j]) {
                printf("%d --> %s\n", i, exits[j].name);
            }
        }
    }

    // Print object locations
    printf("Object Locations:\n");
    for (int i = 0; i < MAX_OBJECTS; i++) {
        printf("%d --> %s\n", objects[i].object, objects[i].name);
    }

    // Start player in Room 0
    int current_room = 0;
    char command[50];
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are in Room 0. What would you like to do?\n");

    // Main loop
    while (1) {
        printf("Enter a command (exit to quit): ");
        fgets(command, sizeof(command), stdin);

        // Handle commands
        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "look") == 0) {
            printf("You are in Room %d.\n", current_room);
            printf("You see:\n");
            for (int i = 0; i < MAX_OBJECTS; i++) {
                if (connections[current_room][objects[i].object]) {
                    printf("- %s\n", objects[i].name);
                }
            }
        } else if (strcmp(command, "go") == 0) {
            char* command_args[3];
            char* exit_name;
            int exit_number;
            sscanf(command, "%s %s", command_args[0], command_args[1]);
            exit_name = command_args[1];
            exit_number = atoi(exit_name);
            if (exit_number < MAX_EXITS && exit_number > 0) {
                for (int i = 0; i < MAX_ROOMS; i++) {
                    if (connections[current_room][exit_number]) {
                        current_room = i;
                        break;
                    }
                }
                printf("You moved to Room %d.\n", current_room);
                printf("You see:\n");
                for (int i = 0; i < MAX_OBJECTS; i++) {
                    if (connections[current_room][objects[i].object]) {
                        printf("- %s\n", objects[i].name);
                    }
                }
            } else {
                printf("Invalid exit number.\n");
            }
        } else if (strcmp(command, "take") == 0) {
            char* command_args[3];
            char* object_name;
            int object_number;
            sscanf(command, "%s %s", command_args[0], command_args[1]);
            object_name = command_args[1];
            object_number = atoi(object_name);
            if (object_number < MAX_OBJECTS && object_number > 0) {
                printf("You took the %s.\n", objects[object_number].name);
                for (int i = 0; i < MAX_OBJECTS; i++) {
                    if (connections[current_room][objects[i].object]) {
                        printf("- %s\n", objects[i].name);
                    }
                }
            } else {
                printf("Invalid object number.\n");
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}