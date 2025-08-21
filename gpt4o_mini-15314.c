//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define BUFFER_SIZE 50

typedef struct {
    char name[20];
    char description[100];
    char event[100];
} Room;

void init_rooms(Room rooms[MAX_ROOMS]) {
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].description, "You are at the entrance of a haunted house.");
    strcpy(rooms[0].event, "A ghost flies past you!");

    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "You see fading photographs on the walls.");
    strcpy(rooms[1].event, "An eerie laughter echoes!");

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "The kitchen is cold and smells like rotten food.");
    strcpy(rooms[2].event, "You hear clinking pots and pans!");

    strcpy(rooms[3].name, "Bedroom");
    strcpy(rooms[3].description, "A bed with tattered sheets sits in the corner.");
    strcpy(rooms[3].event, "A shadow appears at the foot of the bed!");

    strcpy(rooms[4].name, "Cellar");
    strcpy(rooms[4].description, "The cellar is dark and damp.");
    strcpy(rooms[4].event, "You hear whispering all around you!");
}

void print_room(const Room *room) {
    printf("\nYou are in the %s.\n", room->name);
    printf("%s\n", room->description);
    printf("Event: %s\n", room->event);
}

int main() {
    Room rooms[MAX_ROOMS];
    char input[BUFFER_SIZE];
    int current_room = 0;

    init_rooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");
    print_room(&rooms[current_room]);

    while (1) {
        printf("\nEnter a command (go <room>, look, exit): ");
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strncmp(input, "go ", 3) == 0) {
            if (strcmp(input + 3, "Entrance") == 0)
                current_room = 0;
            else if (strcmp(input + 3, "Living Room") == 0)
                current_room = 1;
            else if (strcmp(input + 3, "Kitchen") == 0)
                current_room = 2;
            else if (strcmp(input + 3, "Bedroom") == 0)
                current_room = 3;
            else if (strcmp(input + 3, "Cellar") == 0)
                current_room = 4;
            else {
                printf("The room you want to go to does not exist.\n");
                continue;
            }
            print_room(&rooms[current_room]);
        } else if (strcmp(input, "look") == 0) {
            printf("You look around.\n");
            print_room(&rooms[current_room]);
        } else if (strcmp(input, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Try 'go <room>', 'look', or 'exit'.\n");
        }
    }

    return 0;
}