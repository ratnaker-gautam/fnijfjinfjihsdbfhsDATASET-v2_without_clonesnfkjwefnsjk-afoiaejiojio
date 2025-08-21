//GPT-4o-mini DATASET v1.0 Category: Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 5
#define BUFFER_SIZE 100

typedef struct {
    char name[50];
    int found;
} Item;

typedef struct {
    char name[50];
    char description[200];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

Room rooms[MAX_ROOMS];
int currentRoomIndex = 0;

void initializeRooms() {
    // Room 1
    strcpy(rooms[0].name, "Dark Cave");
    strcpy(rooms[0].description, "You are in a dark, damp cave. The only exit is to the north.");
    strcpy(rooms[0].items[0].name, "Old Lantern");
    rooms[0].items[0].found = 0;
    rooms[0].itemCount = 1;
    
    // Room 2
    strcpy(rooms[1].name, "Bright Forest");
    strcpy(rooms[1].description, "You are in a bright forest. There are paths leading east and west.");
    strcpy(rooms[1].items[0].name, "Mystic Herb");
    rooms[1].items[0].found = 0;
    rooms[1].itemCount = 1;

    // Room 3
    strcpy(rooms[2].name, "Ancient Ruins");
    strcpy(rooms[2].description, "You find yourself among ancient ruins. There's a strange whispering sound.");
    strcpy(rooms[2].items[0].name, "Ancient Scroll");
    rooms[2].items[0].found = 0;
    rooms[2].itemCount = 1;

    // Room 4
    strcpy(rooms[3].name, "Enchanted Lake");
    strcpy(rooms[3].description, "The lake glows with a magical light. There's an eerie calmness here.");
    rooms[3].itemCount = 0;

    // Room 5
    strcpy(rooms[4].name, "Treasure Room");
    strcpy(rooms[4].description, "You've reached the hidden treasure room!");
    rooms[4].itemCount = 0;
}

void displayRoom() {
    printf("You are in: %s\n", rooms[currentRoomIndex].name);
    printf("%s\n", rooms[currentRoomIndex].description);
    
    if (rooms[currentRoomIndex].itemCount > 0) {
        printf("You see the following items here:\n");
        for (int i = 0; i < rooms[currentRoomIndex].itemCount; i++) {
            if (!rooms[currentRoomIndex].items[i].found) {
                printf("- %s\n", rooms[currentRoomIndex].items[i].name);
            }
        }
    } else {
        printf("There are no items here.\n");
    }
}

void pickItem() {
    for (int i = 0; i < rooms[currentRoomIndex].itemCount; i++) {
        if (!rooms[currentRoomIndex].items[i].found) {
            rooms[currentRoomIndex].items[i].found = 1;
            printf("You picked up the %s.\n", rooms[currentRoomIndex].items[i].name);
            return;
        }
    }
    printf("There are no more items to pick here!\n");
}

void changeRoom(int newRoomIndex) {
    if (newRoomIndex >= 0 && newRoomIndex < MAX_ROOMS) {
        currentRoomIndex = newRoomIndex;
    } else {
        printf("You can't go that way!\n");
    }
}

void printHelp() {
    printf("Available Commands:\n");
    printf("1. look - Check your current surroundings\n");
    printf("2. pick - Pick up an item\n");
    printf("3. go <room_number> - Move to a different room (0-4)\n");
    printf("4. quit - Exit the game\n");
}

int main() {
    char command[BUFFER_SIZE];

    initializeRooms();
    
    printf("Welcome to the Adventure Game!\n");
    printHelp();

    while (1) {
        displayRoom();

        printf("Enter a command: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "look") == 0) {
            // Already handled in displayRoom() 
        } else if (strcmp(command, "pick") == 0) {
            pickItem();
        } else if (strncmp(command, "go ", 3) == 0) {
            int roomToGo;
            sscanf(command + 3, "%d", &roomToGo);
            changeRoom(roomToGo);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for a list of commands.\n");
        }
    }

    return 0;
}