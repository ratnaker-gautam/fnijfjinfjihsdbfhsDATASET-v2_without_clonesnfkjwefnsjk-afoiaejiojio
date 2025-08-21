//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define MAX_CHARACTERS 5
#define MAX_ITEMS 5
#define MAX_ACTIONS 3

typedef struct {
    char name[20];
    char description[100];
} Item;

typedef struct {
    char name[20];
    char catchphrase[100];
} Character;

typedef struct {
    char name[20];
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
    int isHaunted;
} Room;

Room house[MAX_ROOMS];
Character characters[MAX_CHARACTERS];
int currentRoomIndex = 0;

void initHouse();
void displayRoom();
void interactWithCharacter();
void searchRoom();
void displayMenu();
void performAction(int choice);

int main() {
    srand(time(NULL));
    initHouse();
    
    while (1) {
        displayRoom();
        displayMenu();
        
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("You have exited the haunted house. Goodbye!\n");
            break;
        } else {
            performAction(choice);
        }
    }
    
    return 0;
}

void initHouse() {
    // Initialize Rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(house[i].name, "Room %d", i + 1);
        sprintf(house[i].description, "This is the eerily quiet %s. Shadows seem to linger here.", house[i].name);
        house[i].itemCount = (rand() % (MAX_ITEMS + 1));
        house[i].isHaunted = rand() % 2;

        // Initialize Items in the Room
        for (int j = 0; j < house[i].itemCount; j++) {
            sprintf(house[i].items[j].name, "Item %d", j + 1);
            sprintf(house[i].items[j].description, "A mysterious %s lies here.", house[i].items[j].name);
        }
    }

    // Initialize Characters
    strcpy(characters[0].name, "Ghost");
    strcpy(characters[0].catchphrase, "Boo! I'm here for your soul!");

    strcpy(characters[1].name, "Zombie");
    strcpy(characters[1].catchphrase, "Brains... I need brains!");

    strcpy(characters[2].name, "Vampire");
    strcpy(characters[2].catchphrase, "I vant to suck your blood!");

    strcpy(characters[3].name, "Witch");
    strcpy(characters[3].catchphrase, "Double, bubble, toil and trouble!");

    strcpy(characters[4].name, "Skeleton");
    strcpy(characters[4].catchphrase, "I'm just dying to meet you!");
}

void displayRoom() {
    system("clear");
    printf("You are in: %s\n", house[currentRoomIndex].name);
    printf("%s\n", house[currentRoomIndex].description);
    
    if (house[currentRoomIndex].isHaunted) {
        printf("The room seems to be haunted! Beware!\n");
    }

    printf("Items in the room:\n");
    for (int i = 0; i < house[currentRoomIndex].itemCount; i++) {
        printf("- %s: %s\n", house[currentRoomIndex].items[i].name, house[currentRoomIndex].items[i].description);
    }

    printf("Characters you can interact with:\n");
    for (int i = 0; i < MAX_CHARACTERS; i++) {
        if (rand() % 2 == 0) { // Randomly displaying characters
            printf("- %s: %s\n", characters[i].name, characters[i].catchphrase);
        }
    }
}

void displayMenu() {
    printf("\nAvailable actions:\n");
    printf("1. Interact with a character\n");
    printf("2. Search the room\n");
    printf("0. Exit\n");
}

void performAction(int choice) {
    switch (choice) {
        case 1:
            interactWithCharacter();
            break;
        case 2:
            searchRoom();
            break;
        default:
            printf("Invalid choice! Try again.\n");
            break;
    }
}

void interactWithCharacter() {
    int characterIndex = rand() % MAX_CHARACTERS;
    printf("You approach the %s.\n", characters[characterIndex].name);
    printf("They say: \"%s\"\n\n", characters[characterIndex].catchphrase);
}

void searchRoom() {
    if (house[currentRoomIndex].itemCount > 0) {
        printf("You found:\n");
        for (int j = 0; j < house[currentRoomIndex].itemCount; j++) {
            printf("- %s: %s\n", house[currentRoomIndex].items[j].name, house[currentRoomIndex].items[j].description);
        }
    } else {
        printf("You search but find nothing of interest.\n");
    }
    printf("\n");
}