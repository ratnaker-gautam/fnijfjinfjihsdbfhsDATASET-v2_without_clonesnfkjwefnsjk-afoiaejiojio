//GPT-4o-mini DATASET v1.0 Category: Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3
#define NAME_LENGTH 50
#define BUFFER_SIZE 100

typedef struct {
    char name[NAME_LENGTH];
    char description[BUFFER_SIZE];
} Item;

typedef struct {
    char name[NAME_LENGTH];
    char description[BUFFER_SIZE];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    // Room 1
    strcpy(rooms[0].name, "Cave Entrance");
    strcpy(rooms[0].description, "You stand at the entrance of a dark cave. It feels eerie.");
    strcpy(rooms[0].items[0].name, "Old Lantern");
    strcpy(rooms[0].items[0].description, "A dusty lantern that might still work.");
    rooms[0].itemCount = 1;

    // Room 2
    strcpy(rooms[1].name, "Treasure Room");
    strcpy(rooms[1].description, "This room gleams with gold and jewels!");
    strcpy(rooms[1].items[0].name, "Golden Crown");
    strcpy(rooms[1].items[0].description, "A crown encrusted with diamonds.");
    strcpy(rooms[1].items[1].name, "Silver Coins");
    strcpy(rooms[1].items[1].description, "A bag of shiny silver coins.");
    rooms[1].itemCount = 2;

    // Room 3
    strcpy(rooms[2].name, "Dark Hallway");
    strcpy(rooms[2].description, "A long corridor filled with shadows.");
    strcpy(rooms[2].items[0].name, "Mysterious Book");
    strcpy(rooms[2].items[0].description, "A book filled with strange symbols.");
    rooms[2].itemCount = 1;

    // Room 4
    strcpy(rooms[3].name, "Ancient Chamber");
    strcpy(rooms[3].description, "An old chamber filled with relics.");
    strcpy(rooms[3].items[0].name, "Crystal Orb");
    strcpy(rooms[3].items[0].description, "An orb that glows with an inner light.");
    rooms[3].itemCount = 1;

    // Room 5
    strcpy(rooms[4].name, "Exit");
    strcpy(rooms[4].description, "You can see the outside world! You've found your way out.");
    rooms[4].itemCount = 0; // No items in exit room
}

void displayRoom(Room room) {
    printf("\nYou are in: %s\n", room.name);
    printf("%s\n", room.description);
    if (room.itemCount > 0) {
        printf("You see:\n");
        for (int i = 0; i < room.itemCount; i++) {
            printf("- %s: %s\n", room.items[i].name, room.items[i].description);
        }
    }
}

void playGame() {
    char command[BUFFER_SIZE];
    int currentRoom = 0; // start at the first room

    while (1) {
        displayRoom(rooms[currentRoom]);
        printf("What do you want to do? (look, take <item>, move <room>, quit): ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strcmp(command, "look") == 0) {
            // Just show the room again
            continue;
        } else if (strncmp(command, "take ", 5) == 0) {
            char itemName[NAME_LENGTH];
            sscanf(command + 5, "%s", itemName);
            int found = 0;

            for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
                if (strcmp(rooms[currentRoom].items[i].name, itemName) == 0) {
                    printf("You took the %s!\n", rooms[currentRoom].items[i].name);
                    found = 1;
                    // Here you could add to inventory or similar
                    break;
                }
            }

            if (!found) {
                printf("There's no %s here.\n", itemName);
            }
        } else if (strncmp(command, "move ", 5) == 0) {
            char roomName[NAME_LENGTH];
            sscanf(command + 5, "%s", roomName);

            if (strcmp(roomName, "Treasure") == 0 && currentRoom == 0) {
                currentRoom = 1; // Move from Cave to Treasure Room
            } else if (strcmp(roomName, "Dark") == 0 && currentRoom == 1) {
                currentRoom = 2; // Move to Dark Hallway
            } else if (strcmp(roomName, "Ancient") == 0 && currentRoom == 2) {
                currentRoom = 3; // Move to Ancient Chamber
            } else if (strcmp(roomName, "Exit") == 0 && currentRoom == 3) {
                currentRoom = 4; // Move to Exit
            } else {
                printf("You can't move there!\n");
            }

            if (currentRoom == MAX_ROOMS - 1) {
                printf("Congratulations! You've made it to the exit!\n");
                break; // Exit game
            }
        } else {
            printf("Invalid command.\n");
        }
    }
}

int main() {
    initializeRooms();
    printf("Welcome to the Text Adventure: The Quest for the Lost Treasure!\n");
    playGame();
    return 0;
}