//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CITIES 5
#define BUFFER_SIZE 256

typedef struct {
    char name[BUFFER_SIZE];
    int year;
} City;

typedef struct {
    City cities[MAX_CITIES];
    int count;
} Timeline;

void initializeTimeline(Timeline *timeline) {
    strcpy(timeline->cities[0].name, "Ancient Rome");
    timeline->cities[0].year = 753; // Founded in 753 BC
    strcpy(timeline->cities[1].name, "Medieval London");
    timeline->cities[1].year = 1066; // Norman Conquest
    strcpy(timeline->cities[2].name, "Modern Paris");
    timeline->cities[2].year = 1789; // French Revolution
    strcpy(timeline->cities[3].name, "Future Tokyo");
    timeline->cities[3].year = 2050; // Fictional future year
    strcpy(timeline->cities[4].name, "Interstellar Colony");
    timeline->cities[4].year = 3000; // Fictional future year
    timeline->count = MAX_CITIES;
}

void printTimeline(Timeline *timeline) {
    printf("Available Time Travel Destinations:\n");
    for (int i = 0; i < timeline->count; i++) {
        printf("%d: %s (Year %d)\n", i + 1, timeline->cities[i].name, timeline->cities[i].year);
    }
}

void travelToDestination(Timeline *timeline, int destination) {
    if (destination < 1 || destination > timeline->count) {
        printf("Invalid destination!\n");
        return;
    }
    
    City selectedCity = timeline->cities[destination - 1];
    printf("*** Traveling to %s, Year %d... ***\n", selectedCity.name, selectedCity.year);
    
    // Simulate time travel effects
    printf("You arrive in %s.\n", selectedCity.name);
    if (selectedCity.year < 2023) {
        printf("You are greeted by individuals wearing historical attire. It seems you have arrived in a time long past.\n");
    } else if (selectedCity.year == 2023) {
        printf("You see a city buzzing with modern life. Everything feels familiar yet strange.\n");
    } else {
        printf("You witness futuristic technologies and advancements that boggle your mind. Welcome to the future!\n");
    }
    
    // Allow user to explore for a while
    printf("You have 10 seconds to explore this place...\n");
    for (int i = 10; i > 0; i--) {
        printf("%d...\n", i);
        sleep(1);
    }
    
    printf("Preparing to return to the present...\n");
}

int main() {
    Timeline timeline;
    initializeTimeline(&timeline);
    
    int choice;
    while (1) {
        printTimeline(&timeline);
        printf("Choose a destination to travel (1-%d) or 0 to exit: ", MAX_CITIES);
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Exiting Time Travel Simulator. Goodbye!\n");
            break;
        }

        travelToDestination(&timeline, choice);
    }
    
    return 0;
}