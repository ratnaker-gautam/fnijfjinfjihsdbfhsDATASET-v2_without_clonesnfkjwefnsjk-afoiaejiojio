//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100

struct Room {
    char name[20];
    char description[100];
    int north;
    int south;
    int east;
    int west;
};

struct Room rooms[MAX_ROOMS];
int numRooms = 0;

void createRoom(char *name, char *description) {
    strcpy(rooms[numRooms].name, name);
    strcpy(rooms[numRooms].description, description);
    rooms[numRooms].north = -1;
    rooms[numRooms].south = -1;
    rooms[numRooms].east = -1;
    rooms[numRooms].west = -1;
    numRooms++;
}

void connectRooms(int room1, int room2, char direction) {
    switch (direction) {
    case 'n':
        rooms[room1].north = room2;
        rooms[room2].south = room1;
        break;
    case 's':
        rooms[room1].south = room2;
        rooms[room2].north = room1;
        break;
    case 'e':
        rooms[room1].east = room2;
        rooms[room2].west = room1;
        break;
    case 'w':
        rooms[room1].west = room2;
        rooms[room2].east = room1;
        break;
    }
}

void printRoom(int room) {
    printf("%s\n\n", rooms[room].name);
    printf("%s\n\n", rooms[room].description);
    if (rooms[room].north != -1) {
        printf("To the north, you see %s.\n", rooms[rooms[room].north].name);
    }
    if (rooms[room].south != -1) {
        printf("To the south, you see %s.\n", rooms[rooms[room].south].name);
    }
    if (rooms[room].east != -1) {
        printf("To the east, you see %s.\n", rooms[rooms[room].east].name);
    }
    if (rooms[room].west != -1) {
        printf("To the west, you see %s.\n", rooms[rooms[room].west].name);
    }
}

int main() {
    srand(time(NULL));

    // Create the rooms
    createRoom("The Hall of Mirrors", "A vast hall lined with mirrors that reflect your every move.");
    createRoom("The Library of Secrets", "A labyrinthine library filled with books that whisper forgotten knowledge.");
    createRoom("The Garden of Dreams", "A surreal garden where flowers bloom in impossible colors and the air is thick with the scent of magic.");
    createRoom("The Throne Room of Madness", "A grand throne room where a mad king sits upon a throne made of bones.");
    createRoom("The Void", "An empty space where all sense of direction is lost.");

    // Connect the rooms
    connectRooms(0, 1, 'n');
    connectRooms(1, 2, 'e');
    connectRooms(2, 3, 's');
    connectRooms(3, 4, 'w');

    // Start the game
    int currentRoom = 0;
    while (1) {
        printRoom(currentRoom);

        char input[10];
        printf("> ");
        scanf("%s", input);

        if (strcmp(input, "n") == 0 && rooms[currentRoom].north != -1) {
            currentRoom = rooms[currentRoom].north;
        } else if (strcmp(input, "s") == 0 && rooms[currentRoom].south != -1) {
            currentRoom = rooms[currentRoom].south;
        } else if (strcmp(input, "e") == 0 && rooms[currentRoom].east != -1) {
            currentRoom = rooms[currentRoom].east;
        } else if (strcmp(input, "w") == 0 && rooms[currentRoom].west != -1) {
            currentRoom = rooms[currentRoom].west;
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            printf("Invalid input.\n");
        }
    }

    return 0;
}