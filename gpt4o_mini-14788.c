//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_GHOSTS 3
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int scared;
} Ghost;

typedef struct {
    char description[256];
    int hasGhost;
    Ghost ghost;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;
int totalScares = 0;

void initializeRooms() {
    strcpy(rooms[0].description, "You are in a dimly lit hallway. A door leads to the living room.");
    rooms[0].hasGhost = rand() % 2;  // Randomly place a ghost

    strcpy(rooms[1].description, "You've entered the living room. A flickering light bulb dims the room.");
    rooms[1].hasGhost = rand() % 2;

    strcpy(rooms[2].description, "This is the kitchen. You can smell something rotting.");
    rooms[2].hasGhost = rand() % 2;

    strcpy(rooms[3].description, "You've stepped into the basement. It's cold and damp.");
    rooms[3].hasGhost = rand() % 2;

    strcpy(rooms[4].description, "Welcome to the attic. A mannequin stares at you from the corner.");
    rooms[4].hasGhost = rand() % 2;
}

void interactWithGhost(Ghost ghost) {
    if (ghost.scared) {
        printf("Oh no! %s scared you! You lost your mind for a moment!\n", ghost.name);
        totalScares++;
    } else {
        printf("You encountered %s, but this ghost seems friendly.\n", ghost.name);
    }
}

void enterRoom() {
    printf("%s\n", rooms[currentRoom].description);
    if (rooms[currentRoom].hasGhost) {
        strcpy(rooms[currentRoom].ghost.name, "Spooky Ghost");
        rooms[currentRoom].ghost.scared = rand() % 2; // Randomly determined scare level
        interactWithGhost(rooms[currentRoom].ghost);
    } else {
        printf("It's empty. You feel a little safer...\n");
    }
}

void moveToRoom(int room) {
    if (room < 0 || room >= MAX_ROOMS) {
        printf("You can't go that way!\n");
        return;
    }
    currentRoom = room;
    enterRoom();
}

void showMenu() {
    printf("You can move to the following rooms:\n");
    printf("1. Hallway\n");
    printf("2. Living Room\n");
    printf("3. Kitchen\n");
    printf("4. Basement\n");
    printf("5. Attic\n");
    printf("6. Quit\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeRooms();
    
    printf("Welcome to the Haunted House Simulator!\n");
    enterRoom();

    while (1) {
        showMenu();
        int choice;
        printf("Choose a room to enter (1-6): ");
        scanf("%d", &choice);

        if (choice == 6) {
            printf("Thanks for visiting! You encountered a total of %d scares.\n", totalScares);
            break;
        } else {
            moveToRoom(choice - 1);
        }

        printf("\n");
    }

    return 0;
}