//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char name[30];
    int scareFactor;
    int itemFound;
} Room;

typedef struct {
    char name[30];
    int isFound;
} Item;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];

void initializeRooms() {
    strcpy(rooms[0].name, "The Abandoned Living Room");
    rooms[0].scareFactor = 5;
    rooms[0].itemFound = 0;

    strcpy(rooms[1].name, "The Dark Basement");
    rooms[1].scareFactor = 7;
    rooms[1].itemFound = 0;

    strcpy(rooms[2].name, "The Haunted Kitchen");
    rooms[2].scareFactor = 6;
    rooms[2].itemFound = 0;
    
    strcpy(rooms[3].name, "The Creepy Bedroom");
    rooms[3].scareFactor = 8;
    rooms[3].itemFound = 0;

    strcpy(rooms[4].name, "The Eerie Attic");
    rooms[4].scareFactor = 9;
    rooms[4].itemFound = 0;
}

void initializeItems() {
    strcpy(items[0].name, "Old Key");
    items[0].isFound = 0;

    strcpy(items[1].name, "Haunted Portrait");
    items[1].isFound = 0;

    strcpy(items[2].name, "Cursed Necklace");
    items[2].isFound = 0;
}

void displayRoom(int roomIndex) {
    printf("You enter %s.\n", rooms[roomIndex].name);
    printf("Scare Factor: %d\n", rooms[roomIndex].scareFactor);
    
    if (!rooms[roomIndex].itemFound) {
        printf("You see an item here: %s\n", items[roomIndex % MAX_ITEMS].name);
    } else {
        printf("This room is empty.\n");
    }
}

void enterRoom(int roomIndex) {
    if (roomIndex < 0 || roomIndex >= MAX_ROOMS) {
        printf("Invalid room selection.\n");
        return;
    }

    displayRoom(roomIndex);
    
    if (!rooms[roomIndex].itemFound) {
        printf("Do you want to take the item? (y/n): ");
        char response;
        scanf(" %c", &response);
        if (response == 'y') {
            rooms[roomIndex].itemFound = 1;
            items[roomIndex % MAX_ITEMS].isFound = 1;
            printf("You took the item: %s.\n", items[roomIndex % MAX_ITEMS].name);
        }
    }

    int scareChance = rand() % 10 + 1;
    if (scareChance <= rooms[roomIndex].scareFactor) {
        printf("BOO! You got scared!\n");
        printf("You lost your cool and ran back!\n");
    } else {
        printf("You feel a chill down your spine but manage to stay calm.\n");
    }
}

int main() {
    srand(time(NULL));
    initializeRooms();
    initializeItems();

    int roomChoice;
    while (1) {
        printf("\n--- Haunted House Simulator ---\n");
        printf("Choose a room to enter:\n");
        for (int i = 0; i < MAX_ROOMS; i++) {
            printf("%d. %s\n", i+1, rooms[i].name);
        }
        printf("%d. Exit the house\n", MAX_ROOMS + 1);
        printf("Enter your choice: ");
        scanf("%d", &roomChoice);

        if (roomChoice == MAX_ROOMS + 1) {
            printf("You decided to leave the haunted house. Good choice!\n");
            break;
        }

        enterRoom(roomChoice - 1);
    }

    printf("Thank you for playing the Haunted House Simulator!\n");
    return 0;
}