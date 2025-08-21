//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 6
#define MAX_NAME_LENGTH 50

typedef struct Room {
    char name[MAX_NAME_LENGTH];
    char description[256];
    int dangerLevel;
} Room;

void initializeRooms(Room rooms[]);
void playGame(Room rooms[]);
void displayRoom(const Room *room);
void getUserChoice(int *choice);
int getRandomOutcome(const Room *room);
void displayOutcome(int outcome, const char *roomName);

int main() {
    Room rooms[MAX_ROOMS];

    initializeRooms(rooms);
    playGame(rooms);

    return 0;
}

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Creepy Hallway");
    strcpy(rooms[0].description, "The air feels heavy, and shadows dance on the walls.");
    rooms[0].dangerLevel = 5;

    strcpy(rooms[1].name, "Abandoned Kitchen");
    strcpy(rooms[1].description, "Dust covers the old appliances, with eerie silence lingering.");
    rooms[1].dangerLevel = 3;

    strcpy(rooms[2].name, "Ghostly Library");
    strcpy(rooms[2].description, "Bookshelves creak, and you can hear whispers of forgotten tales.");
    rooms[2].dangerLevel = 4;

    strcpy(rooms[3].name, "Haunted Bedroom");
    strcpy(rooms[3].description, "The bed is unmade, and chilling laughter echoes.");
    rooms[3].dangerLevel = 6;

    strcpy(rooms[4].name, "Spooky Basement");
    strcpy(rooms[4].description, "Pitch black darkness hangs thick, hiding unspeakable horrors.");
    rooms[4].dangerLevel = 7;

    strcpy(rooms[5].name, "Sinister Attic");
    strcpy(rooms[5].description, "Old furniture and cobwebs give an unsettling feel.");
    rooms[5].dangerLevel = 8;
}

void playGame(Room rooms[]) {
    int choice = 0;
    int outcome;

    printf("Welcome to the Haunted House Simulator!\n");

    while (choice != 9) {
        printf("\nChoose a room to explore:\n");
        for (int i = 0; i < MAX_ROOMS; i++) {
            printf("%d - %s\n", i + 1, rooms[i].name);
        }
        printf("9 - Exit\n");
        getUserChoice(&choice);

        if (choice >= 1 && choice <= MAX_ROOMS) {
            displayRoom(&rooms[choice - 1]);
            outcome = getRandomOutcome(&rooms[choice - 1]);
            displayOutcome(outcome, rooms[choice - 1].name);
        }
    }

    printf("Thanks for playing the Haunted House Simulator! Goodbye!\n");
}

void displayRoom(const Room *room) {
    printf("\nYou have entered the %s.\n", room->name);
    printf("%s\n", room->description);
}

void getUserChoice(int *choice) {
    printf("Enter your choice: ");
    scanf("%d", choice);
}

int getRandomOutcome(const Room *room) {
    srand(time(NULL)); // Seed for random number generation
    return rand() % (10 - room->dangerLevel) + room->dangerLevel;
}

void displayOutcome(int outcome, const char *roomName) {
    if (outcome < 5) {
        printf("You got lucky in the %s! Nothing happened.\n", roomName);
    } else if(outcome < 8) {
        printf("A ghost appeared in the %s! You managed to escape.\n", roomName);
    } else {
        printf("A terrifying creature attacked you in the %s! You have to run for your life!\n", roomName);
    }
}