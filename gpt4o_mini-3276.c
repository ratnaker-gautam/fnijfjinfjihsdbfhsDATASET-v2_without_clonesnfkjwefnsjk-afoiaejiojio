//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_EVENTS 3

typedef struct {
    char name[50];
    char description[200];
    int visited;
} Room;

typedef struct {
    char eventDescription[100];
} Event;

Room rooms[MAX_ROOMS];
Event events[MAX_EVENTS];
int currentRoom;

void initializeRooms() {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You stand at the entrance of a creepy house. Shadows dance on the walls as the door creaks shut behind you.");
    rooms[0].visited = 0;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "The dusty shelves are filled with ancient books. An eerie silence fills the air.");
    rooms[1].visited = 0;

    strcpy(rooms[2].name, "Dining Room");
    strcpy(rooms[2].description, "A long table is set for a feast long forgotten. The chairs seem to move slightly as if occupied.");
    rooms[2].visited = 0;

    strcpy(rooms[3].name, "Attic");
    strcpy(rooms[3].description, "The attic is filled with cobwebs and old trunks. You can feel the presence of something watching you.");
    rooms[3].visited = 0;

    strcpy(rooms[4].name, "Basement");
    strcpy(rooms[4].description, "A dark and damp place, the sound of dripping water echoes. You feel an unsettling chill in your spine.");
    rooms[4].visited = 0;
}

void initializeEvents() {
    strcpy(events[0].eventDescription, "A ghostly apparition appears before you, beckoning you closer.");
    strcpy(events[1].eventDescription, "You hear whispers in the dark that send shivers down your spine.");
    strcpy(events[2].eventDescription, "Suddenly, a cold wind rushes through, and you feel a presence behind you.");
}

void displayRoom() {
    printf("\nYou are in the %s.\n", rooms[currentRoom].name);
    printf("%s\n", rooms[currentRoom].description);
    rooms[currentRoom].visited = 1;

    // Randomly trigger an event
    if (rand() % 2 == 0) {
        printf("%s\n", events[rand() % MAX_EVENTS].eventDescription);
    }
}

void moveToRoom(int roomIndex) {
    if (roomIndex >= 0 && roomIndex < MAX_ROOMS) {
        currentRoom = roomIndex;
    } else {
        printf("You can't go there!\n");
    }
}

void displayMenu() {
    printf("\nChoose your destination:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].visited) {
            printf("%d: Go to the %s\n", i + 1, rooms[i].name);
        }
    }
    printf("0: Exit the haunted house\n");
}

int main() {
    srand(time(0)); // Seed for random number generation
    currentRoom = 0; 

    initializeRooms();
    initializeEvents();

    char choice[10];
    
    printf("Welcome to the Haunted House Simulator!\n");
    while (1) {
        displayRoom();
        displayMenu();
        
        printf("Enter your choice: ");
        fgets(choice, sizeof(choice), stdin);

        int selection = atoi(choice);
        if (selection == 0) {
            printf("You have exited the haunted house. Goodbye!\n");
            break;
        } else {
            moveToRoom(selection - 1);
            if (selection < 1 || selection > MAX_ROOMS) {
                printf("Invalid choice! Please try again.\n");
            }
        }
    }
    
    return 0;
}