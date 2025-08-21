//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SYSTEMS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
    int dangerLevel;
} StarSystem;

void initializeSystems(StarSystem systems[]) {
    const char *names[] = {"Andromeda", "Sirius", "Alpha Centauri", "Betelgeuse", "Proxima"};
    srand(time(NULL));

    for (int i = 0; i < MAX_SYSTEMS; i++) {
        strncpy(systems[i].name, names[i], MAX_NAME_LENGTH);
        systems[i].resources = rand() % 100 + 1; // resources between 1 and 100
        systems[i].dangerLevel = rand() % 10; // danger level between 0 and 9
    }
}

void displaySystems(StarSystem systems[]) {
    printf("=== Available Star Systems ===\n");
    for (int i = 0; i < MAX_SYSTEMS; i++) {
        printf("%d. %s - Resources: %d, Danger Level: %d\n", 
                i + 1, systems[i].name, systems[i].resources, systems[i].dangerLevel);
    }
}

int exploreSystem(StarSystem *system) {
    printf("\nExploring the %s...\n", system->name);
    if (system->dangerLevel > 5) {
        printf("Warning! This system is dangerous.\n");
        int survive = rand() % 2; // 50% chance to survive
        if (survive) {
            printf("You survived the dangers! You collect %d resources.\n", system->resources);
            return system->resources;
        } else {
            printf("You did not survive the dangers! Game Over!\n");
            return 0;
        }
    } else {
        printf("You safely collect %d resources from this system!\n", system->resources);
        return system->resources;
    }
}

int main() {
    StarSystem starSystems[MAX_SYSTEMS];
    initializeSystems(starSystems);

    int totalResources = 0;
    char choice[3];

    printf("Welcome to the Galactic Exploration Game!\n");
    
    while (1) {
        displaySystems(starSystems);

        printf("\nWhich star system do you want to explore? (1-%d) or type 'exit' to quit: ", MAX_SYSTEMS);
        scanf("%s", choice);
        
        if (strcmp(choice, "exit") == 0) {
            printf("Thanks for playing! You collected a total of %d resources.\n", totalResources);
            break;
        }

        int systemIndex = atoi(choice) - 1;

        if (systemIndex >= 0 && systemIndex < MAX_SYSTEMS) {
            totalResources += exploreSystem(&starSystems[systemIndex]);
        } else {
            printf("Invalid choice! Please select a valid star system.\n");
        }
    }

    return 0;
}