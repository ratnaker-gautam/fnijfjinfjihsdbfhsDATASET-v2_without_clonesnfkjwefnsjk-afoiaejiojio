//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define MAX_ROOM_DESCRIPTION_LENGTH 255
#define MAX_NUM_ROOMS 10

typedef struct Room {
    char description[MAX_ROOM_DESCRIPTION_LENGTH];
    int north;
    int east;
    int south;
    int west;
} Room;

void setRoomExit(Room *room, char direction, int exitRoomNumber) {
    switch (direction) {
        case 'n':
            room->north = exitRoomNumber;
            break;
        case 'e':
            room->east = exitRoomNumber;
            break;
        case 's':
            room->south = exitRoomNumber;
            break;
        case 'w':
            room->west = exitRoomNumber;
            break;
        default:
            printf("Invalid direction.\n");
            exit(1);
    }
}

void printRoomDescription(Room *room) {
    printf("%s\n", room->description);
}

Room rooms[MAX_NUM_ROOMS];
int currentRoom = 0;

int main() {
    // Initialize rooms
    strcpy(rooms[0].description, "You are in a dimly lit room. The air is thick with the smell of oil. To the north, you see a door leading to the engine room.");
    setRoomExit(&rooms[0], 'n', 1);

    strcpy(rooms[1].description, "You are in the engine room. The hum of the machinery fills the air. To the south, you see a door leading back to the dimly lit room.");
    setRoomExit(&rooms[1], 's', 0);

    // Game loop
    char input[MAX_INPUT_LENGTH];
    while (1) {
        printRoomDescription(&rooms[currentRoom]);
        fgets(input, MAX_INPUT_LENGTH, stdin);
        if (strlen(input) > 0) {
            if (input[0] == 'q' || input[0] == 'Q') {
                printf("Quitting the game.\n");
                exit(0);
            } else {
                int inputLength = strlen(input);
                for (int i = 0; i < inputLength; i++) {
                    switch (input[i]) {
                        case 'n':
                            if (rooms[currentRoom].north != -1) {
                                currentRoom = rooms[currentRoom].north;
                            } else {
                                printf("There is no door to the north.\n");
                            }
                            break;
                        case 'e':
                            if (rooms[currentRoom].east != -1) {
                                currentRoom = rooms[currentRoom].east;
                            } else {
                                printf("There is no door to the east.\n");
                            }
                            break;
                        case 's':
                            if (rooms[currentRoom].south != -1) {
                                currentRoom = rooms[currentRoom].south;
                            } else {
                                printf("There is no door to the south.\n");
                            }
                            break;
                        case 'w':
                            if (rooms[currentRoom].west != -1) {
                                currentRoom = rooms[currentRoom].west;
                            } else {
                                printf("There is no door to the west.\n");
                            }
                            break;
                        default:
                            printf("Invalid command.\n");
                            break;
                    }
                }
            }
        }
    }

    return 0;
}