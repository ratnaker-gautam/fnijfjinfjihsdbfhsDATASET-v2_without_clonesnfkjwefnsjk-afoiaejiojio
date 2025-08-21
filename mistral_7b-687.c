//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_DESC 100

typedef struct {
    char name[MAX_DESC];
    char desc[MAX_DESC];
    int north;
    int east;
    int south;
    int west;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;

void initRooms() {
    rooms[0].north = -1;
    rooms[0].south = 1;
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].desc, "You are in the entrance hall. There is a door to the north and one to the south.");

    rooms[1].north = 0;
    rooms[1].south = 2;
    strcpy(rooms[1].name, "Room with a View");
    strcpy(rooms[1].desc, "You are in a room with a beautiful view of the valley. There is a door to the south.");

    rooms[2].north = 1;
    rooms[2].south = 0;
    strcpy(rooms[2].name, "Dead End");
    strcpy(rooms[2].desc, "You are in a dead end room. There is a door to the north.");

    rooms[3].east = 0;
    rooms[3].west = 1;
    strcpy(rooms[3].name, "Pit Room");
    strcpy(rooms[3].desc, "You are in a room with a deep pit in the middle. There is a door to the west.");

    rooms[4].west = 0;
    strcpy(rooms[4].name, "Treasure Room");
    strcpy(rooms[4].desc, "You are in the treasure room. Congratulations, you have won the game!");

    for (int i = 5; i < MAX_ROOMS; i++) {
        rooms[i].north = -1;
        rooms[i].south = -1;
        rooms[i].east = -1;
        rooms[i].west = -1;
        strcpy(rooms[i].name, "Untitled Room");
        strcpy(rooms[i].desc, "You are in an untitled room.");
    }
}

void moveRoom(int direction) {
    int nextRoom = currentRoom;

    switch (direction) {
        case 0: // North
            nextRoom = rooms[currentRoom].north;
            break;
        case 1: // East
            nextRoom = rooms[currentRoom].east;
            break;
        case 2: // South
            nextRoom = rooms[currentRoom].south;
            break;
        case 3: // West
            nextRoom = rooms[currentRoom].west;
            break;
        default:
            printf("Invalid direction.\n");
            return;
    }

    if (nextRoom == -1) {
        printf("There is a wall in that direction.\n");
        return;
    }

    currentRoom = nextRoom;
    printf("%s\n%s\n", rooms[currentRoom].name, rooms[currentRoom].desc);
}

void game() {
    initRooms();
    printf("%s\n%s\n", rooms[0].name, rooms[0].desc);

    int command;
    while (1) {
        printf("Which direction do you want to go? (N)orth, (E)ast, (S)outh, (W)est, or (Q)uit? ");
        scanf("%d", &command);

        if (command == 4) {
            break;
        }

        moveRoom(command - 'N');
    }
}

int main() {
    game();
    return 0;
}