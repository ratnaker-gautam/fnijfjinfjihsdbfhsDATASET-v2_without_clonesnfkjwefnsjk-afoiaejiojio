//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 20
#define MAX_ROOM_DESC_LEN 100
#define MAX_ROOM_NAME_LEN 20
#define MAX_ROOM_EXITS_LEN 10
#define MAX_ROOM_ITEMS_LEN 10

typedef struct Room {
    char name[MAX_ROOM_NAME_LEN];
    char description[MAX_ROOM_DESC_LEN];
    char exits[MAX_ROOM_EXITS_LEN];
    char items[MAX_ROOM_ITEMS_LEN];
} Room;

Room rooms[10];

int current_room = 0;

void print_room() {
    printf("%s\n", rooms[current_room].name);
    printf("%s\n", rooms[current_room].description);
    printf("Exits: %s\n", rooms[current_room].exits);
    printf("Items: %s\n", rooms[current_room].items);
}

void process_command(char *cmd) {
    if (strcmp(cmd, "n") == 0) {
        int next_room = current_room + 1;
        if (next_room < 10) {
            current_room = next_room;
            print_room();
        } else {
            printf("You can't go that way.\n");
        }
    } else if (strcmp(cmd, "s") == 0) {
        int next_room = current_room - 1;
        if (next_room >= 0) {
            current_room = next_room;
            print_room();
        } else {
            printf("You can't go that way.\n");
        }
    } else if (strcmp(cmd, "e") == 0) {
        // TODO: Implement east command.
    } else if (strcmp(cmd, "w") == 0) {
        // TODO: Implement west command.
    } else {
        printf("I don't understand that command.\n");
    }
}

int main() {
    // Initialize rooms.
    strcpy(rooms[0].name, "The Foyer");
    strcpy(rooms[0].description, "You are standing in the foyer of a large house. There is a door to the north and a door to the east.");
    strcpy(rooms[0].exits, "n,e");
    strcpy(rooms[0].items, "A key");
    strcpy(rooms[1].name, "The Living Room");
    strcpy(rooms[1].description, "You are standing in the living room of a large house. There is a door to the south and a door to the west.");
    strcpy(rooms[1].exits, "s,w");
    strcpy(rooms[1].items, "A sword");

    // Print the starting room.
    print_room();

    // Get user input.
    while (1) {
        char cmd[MAX_CMD_LEN];
        scanf("%s", cmd);
        process_command(cmd);
    }

    return 0;
}