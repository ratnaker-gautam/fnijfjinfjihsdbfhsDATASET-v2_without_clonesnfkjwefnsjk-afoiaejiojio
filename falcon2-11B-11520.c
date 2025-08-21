//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOM 100
#define MAX_COMMAND 100
#define MAX_TEXT 100

typedef struct {
    char name[MAX_TEXT];
    char desc[MAX_TEXT];
    char command[MAX_COMMAND];
} Room;

int main() {
    Room rooms[MAX_ROOM];
    int num_rooms = 0;
    int room_num = 0;

    // Initialize rooms
    strcpy(rooms[room_num].name, "Start");
    strcpy(rooms[room_num].desc, "You are in a dark room with no windows or doors.");
    strcpy(rooms[room_num].command, "north");
    room_num++;

    strcpy(rooms[room_num].name, "Hallway");
    strcpy(rooms[room_num].desc, "You are in a long hallway with doors on both sides.");
    strcpy(rooms[room_num].command, "north");
    strcpy(rooms[room_num].command, "south");
    strcpy(rooms[room_num].command, "west");
    strcpy(rooms[room_num].command, "east");
    room_num++;

    strcpy(rooms[room_num].name, "Bedroom");
    strcpy(rooms[room_num].desc, "You are in a cozy bedroom with a bed and a dresser.");
    strcpy(rooms[room_num].command, "north");
    room_num++;

    strcpy(rooms[room_num].name, "Kitchen");
    strcpy(rooms[room_num].desc, "You are in a well-stocked kitchen with a fridge, stove, and sink.");
    strcpy(rooms[room_num].command, "north");
    room_num++;

    strcpy(rooms[room_num].name, "Bathroom");
    strcpy(rooms[room_num].desc, "You are in a small bathroom with a shower and toilet.");
    strcpy(rooms[room_num].command, "north");
    room_num++;

    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You are in the Start room. To the north is a Hallway.\n");
    printf("What do you want to do? ");
    fflush(stdin);

    while (1) {
        char command[MAX_COMMAND];
        int choice;
        printf("> ");
        fflush(stdin);
        fgets(command, MAX_COMMAND, stdin);

        // Parse the command
        int room_index = 0;
        while (command[room_index]!= '\0') {
            if (command[room_index] == 'n' || command[room_index] =='s' || command[room_index] == 'e' || command[room_index] == 'w') {
                choice = command[room_index] - 'n';
                break;
            }
            room_index++;
        }

        // Move to the specified room
        if (choice >= 0 && choice < MAX_ROOM) {
            room_num = room_index;
        } else {
            printf("Invalid command.\n");
            continue;
        }

        printf("You are in the %s room. To the ", rooms[room_num].name);
        if (choice == 0) {
            printf("northeast is a ");
        } else if (choice == 1) {
            printf("northwest is a ");
        } else if (choice == 2) {
            printf("southwest is a ");
        } else {
            printf("southeast is a ");
        }
        printf("Hallway.\n");

        // Print room description
        printf("You see a %s.", rooms[room_num].desc);
        printf("\nWhat do you want to do? ");
        fflush(stdin);
    }

    return 0;
}