//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ENCOUNTERS 3
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int found;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[100];
} Encounter;

void initializeItems(Item items[], int size) {
    strcpy(items[0].name, "Magic Stone");
    strcpy(items[1].name, "Ancient Scroll");
    strcpy(items[2].name, "Healing Potion");
    strcpy(items[3].name, "Enchanted Bow");
    strcpy(items[4].name, "Mystic Shield");
    
    for(int i = 0; i < size; i++) {
        items[i].found = 0;
    }
}

void initializeEncounters(Encounter encounters[], int size) {
    strcpy(encounters[0].name, "Fairy");
    strcpy(encounters[0].description, "A beautiful fairy offers you a gift.");
    
    strcpy(encounters[1].name, "Goblin");
    strcpy(encounters[1].description, "A mischievous goblin tries to trick you.");
    
    strcpy(encounters[2].name, "Elven Guardian");
    strcpy(encounters[2].description, "An ancient guardian tests your worthiness.");
}

void displayItems(Item items[], int size) {
    printf("Items collected:\n");
    for(int i = 0; i < size; i++) {
        if (items[i].found) {
            printf("- %s\n", items[i].name);
        }
    }
}

void encounterCreature(Encounter encounters[], int size) {
    int encounterIndex = rand() % size;
    printf("You encounter a %s!\n", encounters[encounterIndex].name);
    printf("%s\n", encounters[encounterIndex].description);
}

void playGame() {
    Item items[MAX_ITEMS];
    Encounter encounters[MAX_ENCOUNTERS];
    int foundItems = 0;
    char choice[MAX_NAME_LENGTH];

    initializeItems(items, MAX_ITEMS);
    initializeEncounters(encounters, MAX_ENCOUNTERS);

    printf("Welcome to Mystic Quest!\n");
    printf("The goal is to find the enchanted crown in the mystical forest.\n");

    while (foundItems < MAX_ITEMS) {
        printf("\nOptions:\n");
        printf("1. Explore the forest\n");
        printf("2. Display collected items\n");
        printf("3. Exit Game\n");
        printf("Choose an option: ");
        fgets(choice, sizeof(choice), stdin);
        
        // Explore the forest
        if (strcmp(choice, "1\n") == 0) {
            if (rand() % 2 == 0) { // Simulate finding an item
                int itemIndex = rand() % MAX_ITEMS;
                if (!items[itemIndex].found) {
                    items[itemIndex].found = 1;
                    printf("You found a %s!\n", items[itemIndex].name);
                    foundItems++;
                } else {
                    printf("You stumbled upon a familiar item and found nothing new.\n");
                }
            } else {
                encounterCreature(encounters, MAX_ENCOUNTERS);
            }
        }
        // Display collected items
        else if (strcmp(choice, "2\n") == 0) {
            displayItems(items, MAX_ITEMS);
        }
        // Exit Game
        else if (strcmp(choice, "3\n") == 0) {
            printf("Thank you for playing Mystic Quest! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
    
    if (foundItems == MAX_ITEMS) {
        printf("Congratulations! You have collected all items!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    playGame();
    return 0;
}