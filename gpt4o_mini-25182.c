//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A faithful servant to guard the castle
typedef struct Servant {
    char name[50];
    int isAwake;
    int candleLight;
    int doorLocked;
} Servant;

// The castle of automated wonders
typedef struct Castle {
    Servant servants[3];
} Castle;

// Function to awaken a servant
void awakenServant(Servant *servant) {
    if (!servant->isAwake) {
        servant->isAwake = 1;
        printf("%s the servant has awakened!\n", servant->name);
    } else {
        printf("%s the servant is already awake!\n", servant->name);
    }
}

// Function to extinguish the candle light
void extinguishCandle(Servant *servant) {
    if (servant->candleLight) {
        servant->candleLight = 0;
        printf("%s has extinguished the candle light!\n", servant->name);
    } else {
        printf("%s found no candle light to extinguish!\n", servant->name);
    }
}

// Function to lock the door
void lockDoor(Servant *servant) {
    if (!servant->doorLocked) {
        servant->doorLocked = 1;
        printf("%s has secured the door with a sturdy lock!\n", servant->name);
    } else {
        printf("%s found the door already locked!\n", servant->name);
    }
}

// The wise wizard spells
void castSpell(Castle *castle) {
    for (int i = 0; i < 3; i++) {
        awakenServant(&castle->servants[i]);
        if (i == 0) {
            castle->servants[i].candleLight = 1; // Light the candle for the first servant
        }
        extinguishCandle(&castle->servants[i]);
        lockDoor(&castle->servants[i]);
    }
}

// Initializing the castle with servants
void initializeCastle(Castle *castle) {
    strcpy(castle->servants[0].name, "Gilbert");
    castle->servants[0].isAwake = 0;
    castle->servants[0].candleLight = 1;
    castle->servants[0].doorLocked = 0;

    strcpy(castle->servants[1].name, "Beatrice");
    castle->servants[1].isAwake = 0;
    castle->servants[1].candleLight = 0;
    castle->servants[1].doorLocked = 0;

    strcpy(castle->servants[2].name, "Reginald");
    castle->servants[2].isAwake = 0;
    castle->servants[2].candleLight = 0;
    castle->servants[2].doorLocked = 0;
}

// The triumphant tale of castle automation
void displayCastleStatus(Castle *castle) {
    printf("\nCastle Status:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s - Awake: %s, Candle Light: %s, Door Locked: %s\n", 
                castle->servants[i].name, 
                castle->servants[i].isAwake ? "Yes" : "No", 
                castle->servants[i].candleLight ? "Yes" : "No", 
                castle->servants[i].doorLocked ? "Yes" : "No");
    }
}

int main() {
    Castle myCastle;
    initializeCastle(&myCastle);

    printf("The Sun rises over the kingdom!\n");
    castSpell(&myCastle);
    
    displayCastleStatus(&myCastle);
    
    printf("\nThe day of automation is upon us!\n");
    return 0;
}