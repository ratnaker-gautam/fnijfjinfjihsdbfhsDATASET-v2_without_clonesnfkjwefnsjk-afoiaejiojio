//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM 10
#define MAX_DESCRIPTION 100

typedef struct room {
    char description[MAX_DESCRIPTION];
    char name[10];
    int east, south, west, north;
} room;

room rooms[MAX_ROOM];

void createRoom(int number, char *name, char *description) {
    strcpy(rooms[number].name, name);
    strcpy(rooms[number].description, description);
    rooms[number].east = -1;
    rooms[number].south = -1;
    rooms[number].west = -1;
    rooms[number].north = -1;
}

void initRooms() {
    int i;

    createRoom(0, "You are in a dark room",
               "The room is pitch black and very quiet. You can't see a thing.\n"
               "There is a door to the east.\n");

    createRoom(1, "A dark hallway",
               "The hallway is dark and cold. You can hear the sound of dripping water.\n"
               "There is a door to the west leading back to the room.\n"
               "To the north, there is a faint light coming from a room.\n");

    createRoom(2, "A dimly lit room",
               "The room is dimly lit, making it hard to see.\n"
               "There is a door to the south leading back to the hallway.\n"
               "There is a table in the center of the room with a piece of paper on it.\n");

    createRoom(3, "A damp basement",
               "The basement is damp and musty. The air is thick with the smell of mold.\n"
               "There is a door to the west leading back to the hallway.\n"
               "There is a rusty ladder leading up to the north.\n");

    rooms[0].east = 1;
    rooms[1].west = 0;
    rooms[1].north = 2;
    rooms[2].south = 1;
    rooms[2].north = 3;
}

void printRoom(int number) {
    printf("%s\n%s\n", rooms[number].description, rooms[number].name);

    if (rooms[number].east >= 0)
        printf("To the east, you see a %s\n", rooms[rooms[number].east].name);

    if (rooms[number].south >= 0)
        printf("To the south, you see a %s\n", rooms[rooms[number].south].name);

    if (rooms[number].west >= 0)
        printf("To the west, you see a %s\n", rooms[rooms[number].west].name);

    if (rooms[number].north >= 0)
        printf("To the north, you see a %s\n", rooms[rooms[number].north].name);
}

int main() {
    int currentRoom = 0;
    char command[10];

    initRooms();

    while (1) {
        printRoom(currentRoom);
        fgets(command, sizeof(command), stdin);

        command[strlen(command) - 1] = '\0'; // remove newline character

        if (strcmp(command, "quit") == 0) {
            break;
        } else if (strcmp(command, "go east") == 0) {
            if (rooms[currentRoom].east >= 0) {
                currentRoom = rooms[currentRoom].east;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(command, "go south") == 0) {
            if (rooms[currentRoom].south >= 0) {
                currentRoom = rooms[currentRoom].south;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(command, "go west") == 0) {
            if (rooms[currentRoom].west >= 0) {
                currentRoom = rooms[currentRoom].west;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(command, "go north") == 0) {
            if (rooms[currentRoom].north >= 0) {
                currentRoom = rooms[currentRoom].north;
            } else {
                printf("You can't go that way.\n");
            }
        } else {
            printf("I don't understand that command.\n");
        }
    }

    return 0;
}