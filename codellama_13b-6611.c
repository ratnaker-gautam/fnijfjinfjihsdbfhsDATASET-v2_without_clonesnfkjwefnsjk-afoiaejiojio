//Code Llama-13B DATASET v1.0 Category: Procedural Space Adventure ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ROOM_NAME_LEN 32
#define MAX_ROOM_DESC_LEN 128

typedef struct {
    char name[MAX_ROOM_NAME_LEN];
    char description[MAX_ROOM_DESC_LEN];
    int x;
    int y;
    int visited;
} Room;

void print_room(Room *room) {
    printf("You are in room %s\n", room->name);
    printf("%s\n", room->description);
}

void move_room(Room *room, int direction) {
    switch (direction) {
        case 1:
            room->y--;
            break;
        case 2:
            room->y++;
            break;
        case 3:
            room->x--;
            break;
        case 4:
            room->x++;
            break;
        default:
            break;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    int num_rooms = 0;

    // Initialize the rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room *room = &rooms[i];
        room->x = rand() % 10;
        room->y = rand() % 10;
        room->visited = 0;
        sprintf(room->name, "Room %d", i);
        sprintf(room->description, "This is room %d", i);
        num_rooms++;
    }

    // Start the adventure
    Room *current_room = &rooms[0];
    print_room(current_room);

    while (1) {
        // Get user input
        char input[100];
        printf("Enter direction (n, s, e, w): ");
        fgets(input, sizeof(input), stdin);
        input[strlen(input) - 1] = '\0';

        // Parse input
        int direction = -1;
        if (strcmp(input, "n") == 0) {
            direction = 1;
        } else if (strcmp(input, "s") == 0) {
            direction = 2;
        } else if (strcmp(input, "e") == 0) {
            direction = 3;
        } else if (strcmp(input, "w") == 0) {
            direction = 4;
        } else {
            printf("Invalid input\n");
            continue;
        }

        // Move to new room
        move_room(current_room, direction);
        current_room = &rooms[current_room->x + current_room->y * MAX_ROOMS];
        current_room->visited = 1;

        // Print current room
        print_room(current_room);
    }

    return 0;
}