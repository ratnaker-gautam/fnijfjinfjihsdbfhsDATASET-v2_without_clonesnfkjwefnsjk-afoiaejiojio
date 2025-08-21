//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[256];
    int dangerLevel; // 1 to 10
} Room;

void initializeRooms(Room rooms[]);
void enterRoom(Room room);
void printMenu();
int getPlayerChoice();

int main() {
    Room rooms[MAX_ROOMS];
    int gameRunning = 1;

    srand(time(NULL)); // Seed the random number generator
    initializeRooms(rooms); // Set up the haunted house rooms

    printf("Welcome to the Haunted House Simulator!\n");

    while (gameRunning) {
        printMenu();
        int choice = getPlayerChoice();
        if (choice >= 1 && choice <= MAX_ROOMS) {
            enterRoom(rooms[choice - 1]);
        } else if (choice == MAX_ROOMS + 1) {
            printf("Exiting the haunted house... Goodbye!\n");
            gameRunning = 0;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "The Spooky Living Room");
    strcpy(rooms[0].description, "A dusty living room with old furniture. You hear strange noises.");
    rooms[0].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[1].name, "The Creepy Basement");
    strcpy(rooms[1].description, "A dark and cold basement. You feel like something is watching you.");
    rooms[1].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[2].name, "The Eerie Kitchen");
    strcpy(rooms[2].description, "An abandoned kitchen with broken dishes and a lingering smell.");
    rooms[2].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[3].name, "The Haunting Bedroom");
    strcpy(rooms[3].description, "A bedroom with rumpled sheets and a ghostly aura.");
    rooms[3].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[4].name, "The Sinister Attic");
    strcpy(rooms[4].description, "An attic filled with old toys and a sense of dread.");
    rooms[4].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[5].name, "The Phantom Library");
    strcpy(rooms[5].description, "Rows of dusty books with whispers echoing among the shelves.");
    rooms[5].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[6].name, "The Cursed Bathroom");
    strcpy(rooms[6].description, "A grimy bathroom that hasn't seen cleaning in years.");
    rooms[6].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[7].name, "The Chilling Hallway");
    strcpy(rooms[7].description, "A long hallway with old portraits whose eyes seem to follow you.");
    rooms[7].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[8].name, "The Mysterious Garage");
    strcpy(rooms[8].description, "An old garage filled with rusty tools and a sense of foreboding.");
    rooms[8].dangerLevel = rand() % 10 + 1;

    strcpy(rooms[9].name, "The Forsaken Garden");
    strcpy(rooms[9].description, "An overgrown garden filled with weeds and hidden secrets.");
    rooms[9].dangerLevel = rand() % 10 + 1;
}

void enterRoom(Room room) {
    printf("\nYou have entered: %s\n", room.name);
    printf("%s\n", room.description);
    printf("Danger Level: %d/10\n", room.dangerLevel);

    if (room.dangerLevel > 7) {
        printf("You feel a chill run down your spine! You should leave quickly!\n");
    } else if (room.dangerLevel > 4) {
        printf("There's an unsettling feeling here. Proceed with caution!\n");
    } else {
        printf("It's safe enough here... for now.\n");
    }
}

void printMenu() {
    printf("\nChoose a room to explore:\n");
    for (int i = 1; i <= MAX_ROOMS; i++) {
        printf("%d. %s\n", i, (i == 1) ? "The Spooky Living Room" :
                      (i == 2) ? "The Creepy Basement" :
                      (i == 3) ? "The Eerie Kitchen" :
                      (i == 4) ? "The Haunting Bedroom" :
                      (i == 5) ? "The Sinister Attic" :
                      (i == 6) ? "The Phantom Library" :
                      (i == 7) ? "The Cursed Bathroom" :
                      (i == 8) ? "The Chilling Hallway" :
                      (i == 9) ? "The Mysterious Garage" :
                      "The Forsaken Garden");
    }
    printf("%d. Exit the Haunted House\n", MAX_ROOMS + 1);
    printf("Enter your choice: ");
}

int getPlayerChoice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}