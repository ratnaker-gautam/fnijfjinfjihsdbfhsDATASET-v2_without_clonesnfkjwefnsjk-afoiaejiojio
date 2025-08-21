//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distance; // in kilometers
} Road;

Road roads[MAX_ROADS];

void initializeRoads() {
    srand(time(0));
    char *roadNames[] = {"Dragon's Den", "Mysterious Marsh", "Pickle Parkway", "Silly Street", 
                         "Wibbly Wobble Way", "Frog Leap Lane", "Cactus Court", "Zebra Zone",
                         "Nutty Boulevard", "Ghostly Glen"};
    
    for(int i = 0; i < MAX_ROADS; i++) {
        strcpy(roads[i].name, roadNames[i]);
        roads[i].distance = rand() % 21 + 1; // Random distance between 1 and 20 km
    }
}

void funnySoundEffects() {
    printf("Beep-boop! Silence! Beep-boop! Ready for adventure! Let’s get lost!\n");
}

void giveDirection(int currentRoad) {
    int nextRoad = (currentRoad + 1) % MAX_ROADS;
    Road roadToTake = roads[nextRoad];

    printf("In 200 meters, turn left onto %s, which is %d kilometers away! Buckle up!\n",
           roadToTake.name, roadToTake.distance);
    
    switch(rand() % 4) {
        case 0:
            printf("Warning: Taking this road may result in spontaneous laughter!\n");
            break;
        case 1:
            printf("Caution: Imaginary creatures may be lurking about!\n");
            break;
        case 2:
            printf("Note: Turn on your turbo booster (if you have one)! Zoom, zoom!\n");
            break;
        case 3:
            printf("Don’t forget to wave at the friendly aliens on %s!\n", roadToTake.name);
            break;
    }
    
    printf("Keep your eyes peeled, or you might miss the most important sign that says ‘BANANA!’\n\n");
}

void startNavigation() {
    printf("Welcome to the Wacky GPS Navigation System!\n");
    funnySoundEffects();
    
    for(int i = 0; i < MAX_ROADS; i++) {
        giveDirection(i);
        printf("Driving on %s...\n", roads[i].name);
        for(int j = 0; j < roads[i].distance; j++) {
            // Simulating driving distance
            if (j % 5 == 0) {
                printf("Last %d km remaining on %s. Keep going! Don't hit that imaginary llama!\n",
                       roads[i].distance - j, roads[i].name);
            }
            sleep(1); // Sleep for a second to simulate time passing
        }
    }
    
    printf("Congratulations! You’ve successfully survived the Wacky GPS Tour!\n");
    printf("Now, where is that banana stand?\n");
}

int main() {
    initializeRoads();
    startNavigation();
    return 0;
}