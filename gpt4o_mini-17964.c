//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_DESC_LENGTH 100
#define MAX_CREATURES 5
#define MAX_CREATURE_NAME_LENGTH 50

typedef struct {
    char name[MAX_CREATURE_NAME_LENGTH];
    char description[MAX_DESC_LENGTH];
} Creature;

typedef struct {
    char description[MAX_DESC_LENGTH];
    Creature creatures[MAX_CREATURES];
    int creatureCount;
} Room;

void generateRoom(Room *room) {
    const char *roomDescriptions[] = {
        "A room filled with floating furniture, the chairs hover at odd angles.",
        "Everything is painted in shades of blue, even the shadows.",
        "The walls bleed colors not yet invented, swirling into oblivion.",
        "A room with a floor made of clouds, you want to sink but cannot.",
        "Strange paintings hang, depicting scenes impossible to interpret."
    };
    room->creatureCount = rand() % (MAX_CREATURES + 1);
    strcpy(room->description, roomDescriptions[rand() % (sizeof(roomDescriptions) / sizeof(char *))]);
}

void generateCreatures(Room *room) {
    const char *creatureNames[] = {
        "Whispering Shadow",
        "Chromatic Beast",
        "Seven-Legged Spider",
        "Dancing Flame",
        "Singing Moss"
    };
    const char *creatureDescriptions[] = {
        "A shadow that whispers secrets to those brave enough to listen.",
        "A creature that reflects every color of the visible spectrum.",
        "An arachnid that hops as if performing ballet.",
        "A bright flame that dances but never burns the surroundings.",
        "Moss that sings ancient songs, echoing through time."
    };
    
    for (int i = 0; i < room->creatureCount; i++) {
        strcpy(room->creatures[i].name, creatureNames[rand() % (sizeof(creatureNames) / sizeof(char *))]);
        strcpy(room->creatures[i].description, creatureDescriptions[rand() % (sizeof(creatureDescriptions) / sizeof(char *))]);
    }
}

void displayRoom(const Room *room) {
    printf("You enter a surreal room.\n");
    printf("%s\n", room->description);
    if (room->creatureCount > 0) {
        printf("You see the following creatures:\n");
        for (int i = 0; i < room->creatureCount; i++) {
            printf(" - %s: %s\n", room->creatures[i].name, room->creatures[i].description);
        }
    } else {
        printf("The room is empty, or perhaps too full to see anything clearly.\n");
    }
}

void initializeGame() {
    srand((unsigned)time(NULL));
    printf("Welcome to the Surreal Rogue-like Game!\n");
    printf("Prepare to enter the bizarre realm of dreams.\n\n");
}

int main() {
    Room rooms[MAX_ROOMS];
    
    initializeGame();
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        generateRoom(&rooms[i]);
        generateCreatures(&rooms[i]);
        displayRoom(&rooms[i]);
        printf("\nPress Enter to enter the next room...\n");
        getchar();
    }

    printf("You have explored the depths of the surreal. Farewell, dreamer!\n");
    return 0;
}