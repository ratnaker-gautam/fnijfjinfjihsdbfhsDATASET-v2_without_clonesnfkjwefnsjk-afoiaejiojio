//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define ROOM_NAME_LENGTH 50
#define INVENTORY_SIZE 10

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char description[200];
} Room;

typedef struct {
    char items[INVENTORY_SIZE][20];
    int count;
} Inventory;

Room rooms[MAX_ROOMS];
Inventory inventory;

void initialize_rooms() {
    strcpy(rooms[0].name, "Control Room");
    strcpy(rooms[0].description, "You are in the Control Room. There are screens everywhere displaying the ship's systems.");

    strcpy(rooms[1].name, "Engine Room");
    strcpy(rooms[1].description, "You are in the Engine Room. You can hear the thrum of the ship's engines.");

    strcpy(rooms[2].name, "Cargo Bay");
    strcpy(rooms[2].description, "You are in the Cargo Bay. There are various crates piled up.");

    strcpy(rooms[3].name, "Maintenance Room");
    strcpy(rooms[3].description, "You are in the Maintenance Room. Tools and parts are scattered everywhere.");

    strcpy(rooms[4].name, "Observation Deck");
    strcpy(rooms[4].description, "You are on the Observation Deck. You can see the stars swirling outside.");
}

void print_room(Room room) {
    printf("Room: %s\n", room.name);
    printf("%s\n", room.description);
}

void add_to_inventory(char *item) {
    if (inventory.count < INVENTORY_SIZE) {
        strcpy(inventory.items[inventory.count], item);
        inventory.count++;
        printf("You have picked up: %s\n", item);
    } else {
        printf("Your inventory is full!\n");
    }
}

void encounter() {
    int event = rand() % 3;
    switch (event) {
        case 0:
            printf("You encountered a friendly alien! It shares knowledge with you.\n");
            break;
        case 1:
            printf("Oh no! A cosmic storm is approaching! You need to escape to safety!\n");
            break;
        case 2:
            printf("You found an ancient artifact in the corner! What could it be?\n");
            add_to_inventory("Ancient Artifact");
            break;
    }
}

void menu() {
    printf("1. Explore the room\n");
    printf("2. Check inventory\n");
    printf("3. Exit game\n");
}

void check_inventory() {
    if (inventory.count == 0) {
        printf("Your inventory is empty.\n");
    } else {
        printf("Your inventory:\n");
        for (int i = 0; i < inventory.count; i++) {
            printf("- %s\n", inventory.items[i]);
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_rooms();
    inventory.count = 0;
    
    int current_room = 0;
    char choice[10];

    while (1) {
        print_room(rooms[current_room]);
        menu();
        printf("Enter your choice: ");
        scanf("%s", choice);

        if (strcmp(choice, "1") == 0) {
            encounter();
        } else if (strcmp(choice, "2") == 0) {
            check_inventory();
        } else if (strcmp(choice, "3") == 0) {
            printf("Exiting game... Safe travels!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
        
        printf("\n");
    }

    return 0;
}