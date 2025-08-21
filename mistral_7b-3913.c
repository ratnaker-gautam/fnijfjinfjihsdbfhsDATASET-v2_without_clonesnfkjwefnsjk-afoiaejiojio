//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_INPUT 100
#define MAX_ROOM 10
#define MAX_DESCRIPTION 200

typedef struct {
    char name[MAX_ROOM];
    char description[MAX_DESCRIPTION];
    int north, south, east, west;
} Room;

Room rooms[MAX_ROOM];
int current_room = 0;

void print_room_description(int room_num) {
    printf("\n%s\n", rooms[room_num].description);
}

void move_room(int direction) {
    int next_room = current_room;

    switch (direction) {
        case 'n': next_room = current_room - 1; break;
        case 's': next_room = current_room + 1; break;
        case 'e': next_room = current_room + rooms[current_room].east; break;
        case 'w': next_room = current_room + rooms[current_room].west; break;
        default: printf("Invalid direction.\n"); return;
    }

    if (next_room < 0 || next_room >= MAX_ROOM) {
        printf("You cannot go that way.\n");
        return;
    }

    current_room = next_room;
    print_room_description(current_room);
}

int main() {
    int i;

    // Initialize rooms
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You are in the entrance hall of the old castle. There is a door to the north and a staircase to the east.\n");
    rooms[0].north = 1;

    strcpy(rooms[1].name, "North Hall");
    strcpy(rooms[1].description, "You are in a long and dark north hall. There is a door to the south.\n");
    rooms[1].south = 0;

    strcpy(rooms[2].name, "East Hall");
    strcpy(rooms[2].description, "You are in the eastern hall. There is a door to the west.\n");
    rooms[2].west = 0;

    rooms[0].east = 2;

    while (1) {
        print_room_description(current_room);
        printf("\nAvailable commands are: 'n' for north, 's' for south, 'e' for east, and 'w' for west. Type 'q' to quit.\n");

        char command[MAX_INPUT];
        fgets(command, MAX_INPUT, stdin);
        command[strcspn(command, "\n")] = 0;

        switch (command[0]) {
            case 'n': move_room('n'); break;
            case 's': move_room('s'); break;
            case 'e': move_room('e'); break;
            case 'w': move_room('w'); break;
            case 'q': exit(0);
            default: printf("Invalid command.\n");
        }
    }

    return 0;
}