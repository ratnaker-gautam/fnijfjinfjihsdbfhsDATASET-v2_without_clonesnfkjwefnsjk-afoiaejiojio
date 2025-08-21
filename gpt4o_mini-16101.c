//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEM_LENGTH 20
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_ITEM_LENGTH];
    int picked;
} Item;

typedef struct {
    char name[MAX_ITEM_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    Item items[3];
} Room;

void initializeRooms(Room rooms[]);
void displayRoom(Room room);
void pickItem(Room *room);
void displayInventory(Item inventory[], int size);
int locateRoom(char *input, Room rooms[]);

int main() {
    Room rooms[MAX_ROOMS];
    Item inventory[3] = { {"", 0}, {"", 0}, {"", 0} };
    int inventorySize = 0;
    char input[100];
    int currentRoomIndex = 0;

    initializeRooms(rooms);
    
    printf("Welcome to the Haunted House Adventure!\n");
    
    while (1) {
        displayRoom(rooms[currentRoomIndex]);
        
        printf("What would you like to do? (type 'exit' to leave the game): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        }

        if (strcmp(input, "pick") == 0) {
            pickItem(&rooms[currentRoomIndex]);
        } else {
            int roomIndex = locateRoom(input, rooms);
            if (roomIndex != -1) {
                currentRoomIndex = roomIndex;
            } else {
                printf("I don't understand that command.\n");
            }
        }

        if (inventorySize > 0) {
            displayInventory(inventory, inventorySize);
        }
        
        printf("\n");
    }

    return 0;
}

void initializeRooms(Room rooms[]) {
    // Initializing rooms and items
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You are in a dark and spooky entrance hall. There is a chandelier hanging from the ceiling.");
    strcpy(rooms[0].items[0].name, "Key");
    rooms[0].items[0].picked = 0;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "The library is filled with ancient books. Dust covers every surface.");
    strcpy(rooms[1].items[0].name, "Book of Spells");
    rooms[1].items[0].picked = 0;
    
    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "The kitchen is creepy and old. You smell something strange.");
    strcpy(rooms[2].items[0].name, "Rotten Food");
    rooms[2].items[0].picked = 0;

    strcpy(rooms[3].name, "Cellar");
    strcpy(rooms[3].description, "A dark cellar with old barrels and strange noises.");
    strcpy(rooms[3].items[0].name, "Ghostly Wine");
    rooms[3].items[0].picked = 0;
    
    strcpy(rooms[4].name, "Attic");
    strcpy(rooms[4].description, "The attic is filled with cobwebs and forgotten items.");
    strcpy(rooms[4].items[0].name, "Family Portrait");
    rooms[4].items[0].picked = 0;
}

void displayRoom(Room room) {
    printf("You are in the %s.\n", room.name);
    printf("%s\n", room.description);
    printf("Items in this room:\n");
    for (int i = 0; i < 3; i++) {
        if (!room.items[i].picked) {
            printf("- %s\n", room.items[i].name);
        }
    }
}

void pickItem(Room *room) {
    for (int i = 0; i < 3; i++) {
        if (!room->items[i].picked) {
            room->items[i].picked = 1;
            printf("You picked up the %s.\n", room->items[i].name);
            return;
        }
    }
    printf("There are no items left to pick in this room.\n");
}

void displayInventory(Item inventory[], int size) {
    printf("Your inventory contains:\n");
    for (int i = 0; i < size; i++) {
        if (inventory[i].picked) {
            printf("- %s\n", inventory[i].name);
        }
    }
}

int locateRoom(char *input, Room rooms[]) {
    if (strcmp(input, "Entrance Hall") == 0) return 0;
    if (strcmp(input, "Library") == 0) return 1;
    if (strcmp(input, "Kitchen") == 0) return 2;
    if (strcmp(input, "Cellar") == 0) return 3;
    if (strcmp(input, "Attic") == 0) return 4;
    return -1;
}