//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 5
#define MAX_ITEMS 3

// Structure to represent an item
typedef struct {
    char name[20];
    int power;
} Item;

// Structure to represent a room
typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

// Function prototypes
void initializeRooms(Room rooms[]);
void displayRoom(Room room);
void exploreRoom(Room *room);
Item createRandomItem();
void scarePlayer();

int main() {
    Room hauntedHouse[NUM_ROOMS];
    srand(time(NULL)); // Seed random number generator

    initializeRooms(hauntedHouse);
    
    printf("Welcome to the Haunted House Simulator!\n");
    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("\nYou enter %s\n", hauntedHouse[i].description);
        exploreRoom(&hauntedHouse[i]);
    }

    printf("\nYou've explored the haunted house. Thank you for playing!\n");
    return 0;
}

// Initialize the haunted house rooms
void initializeRooms(Room rooms[]) {
    // Room descriptions
    const char *descriptions[NUM_ROOMS] = {
        "a dark, creepy attic filled with cobwebs",
        "a dimly lit hallway with flickering lights",
        "a musty old library with books that whisper",
        "a spooky kitchen where pots rattle",
        "a eerie backyard with a chilling graveyard"
    };

    for (int i = 0; i < NUM_ROOMS; i++) {
        strcpy(rooms[i].description, descriptions[i]);
        rooms[i].itemCount = rand() % (MAX_ITEMS + 1); // Random item count between 0 and MAX_ITEMS
        
        // Populate items
        for (int j = 0; j < rooms[i].itemCount; j++) {
            rooms[i].items[j] = createRandomItem();
        }
    }
}

// Display the current room
void displayRoom(Room room) {
    printf("You are in: %s\n", room.description);
    for (int j = 0; j < room.itemCount; j++) {
        printf("You see %s (Power: %d)\n", room.items[j].name, room.items[j].power);
    }
}

// Explore the room and handle interactions
void exploreRoom(Room *room) {
    char choice[10];
    
    // Display the room and its items
    displayRoom(*room);

    printf("Do you want to take an item? (yes/no): ");
    scanf("%s", choice);

    if (strcmp(choice, "yes") == 0 && room->itemCount > 0) {
        printf("You took: %s\n", room->items[0].name);
        room->itemCount--; // Remove the item
        for (int j = 0; j < room->itemCount; j++) {
            room->items[j] = room->items[j + 1]; // Shift items left
        }
    }

    // Random scare event
    if (rand() % 5 == 0) {
        scarePlayer();
    }
}

// Create a random item
Item createRandomItem() {
    Item item;
    const char *itemNames[] = {"Magic Wand", "Ghost Detector", "Potion of Strength"};
    
    strcpy(item.name, itemNames[rand() % 3]);
    item.power = rand() % 100 + 1; // Power between 1 and 100
    
    return item;
}

// Scare the player
void scarePlayer() {
    printf("BOO! A ghost appears and scares you!\n");
    printf("Your heart races as you flee the room!\n");
}