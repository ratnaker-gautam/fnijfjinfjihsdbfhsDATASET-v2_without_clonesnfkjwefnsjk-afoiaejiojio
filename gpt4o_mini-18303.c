//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define NAME_LENGTH 50
#define MAX_CHOICES 3

typedef struct Room {
    char description[256];
    char choices[MAX_CHOICES][100];
    int nextRoom[MAX_CHOICES];
} Room;

void initializeRooms(Room rooms[]) {
    // Populate rooms with descriptions and choices
    strcpy(rooms[0].description, "You stand in a dark foyer. It's dusty and the air feels heavy. There are doors to the left and right. What do you want to do?");
    strcpy(rooms[0].choices[0], "Go left to the library");
    strcpy(rooms[0].choices[1], "Go right to the kitchen");
    strcpy(rooms[0].choices[2], "Leave the house");

    rooms[0].nextRoom[0] = 1; // Library
    rooms[0].nextRoom[1] = 2; // Kitchen
    rooms[0].nextRoom[2] = -1; // Exit

    strcpy(rooms[1].description, "You enter a dimly lit library. Books are strewn everywhere. A ghost appears and laughs. What do you do?");
    strcpy(rooms[1].choices[0], "Read a book");
    strcpy(rooms[1].choices[1], "Run back to the foyer");
    strcpy(rooms[1].choices[2], "Try to talk to the ghost");

    rooms[1].nextRoom[0] = 3; // Ghost reading
    rooms[1].nextRoom[1] = 0; // Back to Foyer
    rooms[1].nextRoom[2] = -1; // End game

    strcpy(rooms[2].description, "The kitchen is cold and eerie. You see a figure in the shadows. Do you:");
    strcpy(rooms[2].choices[0], "Investigate the figure");
    strcpy(rooms[2].choices[1], "Grab a knife from the counter");
    strcpy(rooms[2].choices[2], "Run back to the foyer");

    rooms[2].nextRoom[0] = 4; // Face the figure
    rooms[2].nextRoom[1] = -1; // Game over with knife
    rooms[2].nextRoom[2] = 0; // Back to Foyer

    strcpy(rooms[3].description, "You try to read the book, but it whispers secrets. You are mesmerized forever. Game over.");
    strcpy(rooms[3].choices[0], "Restart");
    strcpy(rooms[3].choices[1], "Exit");
    strcpy(rooms[3].choices[2], "Read another book");

    rooms[3].nextRoom[0] = 0; // Restart
    rooms[3].nextRoom[1] = -1; // End game
    rooms[3].nextRoom[2] = 3; // Stay mesmerized

    strcpy(rooms[4].description, "You approach the figure; it is a ghost! The ghost smiles and vanishes. Congratulations, you've survived!");
    strcpy(rooms[4].choices[0], "Finish");
    strcpy(rooms[4].choices[1], "Explore more");
    strcpy(rooms[4].choices[2], "Exit");
    
    rooms[4].nextRoom[0] = -1; // End game
    rooms[4].nextRoom[1] = 0; // Restart
    rooms[4].nextRoom[2] = -1; // End game
}

void playGame(Room rooms[]) {
    int currentRoom = 0;
    int choice;

    printf("Welcome to the Haunted House Simulator!\n\n");

    while (currentRoom != -1) {
        printf("%s\n", rooms[currentRoom].description);

        for (int i = 0; i < MAX_CHOICES; i++) {
            if (rooms[currentRoom].nextRoom[i] != -1) {
                printf("%d. %s\n", i + 1, rooms[currentRoom].choices[i]);
            }
        }

        printf("\nChoose an option (1-%d): ", MAX_CHOICES);
        scanf("%d", &choice);
        choice--; // Adjust for 0 indexing

        if (choice < 0 || choice >= MAX_CHOICES || rooms[currentRoom].nextRoom[choice] == -1) {
            printf("Invalid choice! Try again.\n\n");
        } else {
            currentRoom = rooms[currentRoom].nextRoom[choice];
            if(currentRoom == -1) {
                printf("Thanks for playing!\n");
            }
        }
        printf("\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    playGame(rooms);
    return 0;
}