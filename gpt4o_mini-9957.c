//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[256];
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
} House;

void initializeHouse(House *house) {
    strcpy(house->rooms[0].name, "Entry Hall");
    strcpy(house->rooms[0].description, "A dark, dusty entry hall. Cobwebs hang in every corner.");
    
    strcpy(house->rooms[1].name, "Living Room");
    strcpy(house->rooms[1].description, "A cozy living room that seems to have been abandoned.");
    
    strcpy(house->rooms[2].name, "Kitchen");
    strcpy(house->rooms[2].description, "The kitchen is filled with rusted pots and eerie shadows.");
    
    strcpy(house->rooms[3].name, "Basement");
    strcpy(house->rooms[3].description, "The basement is damp and reeks of mold. You hear faint whispers.");
    
    strcpy(house->rooms[4].name, "Attic");
    strcpy(house->rooms[4].description, "An attic filled with old furniture and a feeling of dread.");
    
    house->currentRoom = 0;
}

void printCurrentRoom(House *house) {
    printf("\nYou are in the %s.\n", house->rooms[house->currentRoom].name);
    printf("%s\n", house->rooms[house->currentRoom].description);
}

void performAction() {
    int event = rand() % 5;
    switch(event) {
        case 0:
            printf("You hear a ghostly whisper! \"Get out!\"\n");
            break;
        case 1:
            printf("A cold breeze sends shivers down your spine.\n");
            break;
        case 2:
            printf("A door slams shut behind you!\n");
            break;
        case 3:
            printf("You hear laughter echoing in the distance.\n");
            break;
        case 4:
            printf("You feel a presence watching you... it's chilling!\n");
            break;
        default:
            break;
    }
}

void changeRoom(House *house) {
    int option;
    printf("\nWhich room would you like to go to? (1-5 for Entry Hall to Attic, or press 0 to exit): ");
    scanf("%d", &option);
    
    if(option > 0 && option <= MAX_ROOMS) {
        house->currentRoom = option - 1;
        printCurrentRoom(house);
        performAction();
    } else if(option == 0) {
        printf("Exiting the Haunted House. Thank you for playing!\n");
        exit(0);
    } else {
        printf("Invalid option. Try again.\n");
    }
}

int main() {
    srand(time(NULL));
    
    House hauntedHouse;
    initializeHouse(&hauntedHouse);
    
    printf("Welcome to the Haunted House Simulator!\n");
    printCurrentRoom(&hauntedHouse);
    
    while(1) {
        changeRoom(&hauntedHouse);
    }
    
    return 0;
}