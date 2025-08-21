//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DESCRIPTION_LENGTH 256
#define MAX_ITEMS 10

typedef struct {
    char name[30];
    char description[MAX_DESCRIPTION_LENGTH];
} Item;

typedef struct {
    char name[30];
    char description[MAX_DESCRIPTION_LENGTH];
    Item items[MAX_ITEMS];
    int itemCount;
} Location;

void initLocation(Location* loc, const char* name, const char* description) {
    strncpy(loc->name, name, sizeof(loc->name) - 1);
    loc->name[sizeof(loc->name) - 1] = '\0';
    strncpy(loc->description, description, sizeof(loc->description) - 1);
    loc->description[sizeof(loc->description) - 1] = '\0';
    loc->itemCount = 0;
}

void addItemToLocation(Location* loc, const char* itemName, const char* itemDescription) {
    if (loc->itemCount < MAX_ITEMS) {
        strncpy(loc->items[loc->itemCount].name, itemName, sizeof(loc->items[loc->itemCount].name) - 1);
        loc->items[loc->itemCount].name[sizeof(loc->items[loc->itemCount].name) - 1] = '\0';
        strncpy(loc->items[loc->itemCount].description, itemDescription, sizeof(loc->items[loc->itemCount].description) - 1);
        loc->items[loc->itemCount].description[sizeof(loc->items[loc->itemCount].description) - 1] = '\0';
        loc->itemCount++;
    } else {
        printf("Item limit reached in %s.\n", loc->name);
    }
}

void describeLocation(const Location* loc) {
    printf("You are in %s.\n%s\n", loc->name, loc->description);
    if (loc->itemCount > 0) {
        printf("You see:\n");
        for (int i = 0; i < loc->itemCount; i++) {
            printf("- %s: %s\n", loc->items[i].name, loc->items[i].description);
        }
    } else {
        printf("There are no items here.\n");
    }
}

void getRandomEvent() {
    srand(time(NULL));
    int event = rand() % 3; // Randomly pick an event
    switch (event) {
        case 0:
            printf("You hear a strange noise nearby.\n");
            break;
        case 1:
            printf("A gust of wind rustles through the trees.\n");
            break;
        case 2:
            printf("You feel a chill run down your spine.\n");
            break;
    }
}

int main() {
    Location forest;
    initLocation(&forest, "Mystic Forest", "A dense forest filled with ancient trees.");

    addItemToLocation(&forest, "Old Book", "A dusty tome with brittle pages.");
    addItemToLocation(&forest, "Shiny Stone", "A smooth stone that sparkles in the sunlight.");

    int running = 1;
    char command[30];

    while (running) {
        describeLocation(&forest);
        getRandomEvent();
        
        printf("Enter a command (look, exit): ");
        scanf("%s", command);

        if (strcmp(command, "look") == 0) {
            describeLocation(&forest);
        }
        else if (strcmp(command, "exit") == 0) {
            running = 0;
            printf("Exiting the game. Goodbye!\n");
        } else {
            printf("Unknown command! Try again.\n");
        }
    }

    return 0;
}