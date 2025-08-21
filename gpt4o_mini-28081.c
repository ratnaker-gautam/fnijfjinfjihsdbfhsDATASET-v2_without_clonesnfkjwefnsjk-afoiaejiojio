//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SHIPS 5
#define MAX_PLANETS 10
#define MAX_EVENTS 100

typedef struct {
    char name[50];
    int distance;
} Planet;

typedef struct {
    char name[50];
    int fuel_left;
    int crew_status; // 0 - Normal, 1 - Paranoid
} Spaceship;

typedef struct {
    char description[100];
} Event;

Spaceship myShip;
Planet planets[MAX_PLANETS];
Event events[MAX_EVENTS];
int num_events = 0;

void initialize_ship() {
    strcpy(myShip.name, "Spectral Phantom");
    myShip.fuel_left = 100;
    myShip.crew_status = 0;
}

void initialize_planets() {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet_%d", i + 1);
        planets[i].distance = rand() % 200 + 50; // Random distance between 50 and 250
    }
}

void add_event(const char *description) {
    if (num_events < MAX_EVENTS) {
        snprintf(events[num_events].description, sizeof(events[num_events].description), "%s", description);
        num_events++;
    }
}

void space_adventure() {
    int choice;
    while (1) {
        if (myShip.fuel_left <= 0) {
            printf("Out of fuel! Can't go to another destination.\n");
            break;
        }
        
        printf("\nCurrent Ship: %s, Fuel left: %d\n", myShip.name, myShip.fuel_left);
        printf("Select a Planet to explore:\n");
        for (int i = 0; i < MAX_PLANETS; i++) {
            printf("%d. %s (Distance: %d)\n", i + 1, planets[i].name, planets[i].distance);
        }
        printf("%d. Check Ship Status\n", MAX_PLANETS + 1);
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }
        
        if (choice > 0 && choice <= MAX_PLANETS) {
            int travel_cost = planets[choice - 1].distance;
            if (myShip.fuel_left < travel_cost) {
                printf("Not enough fuel to reach %s.\n", planets[choice - 1].name);
            } else {
                myShip.fuel_left -= travel_cost;
                printf("Traveling to %s...\n", planets[choice - 1].name);

                // Add paranoia event upon arrival
                if ((rand() % 10) < 3) {
                    myShip.crew_status = 1; // Mark crew as paranoid after bad events.
                    add_event("Crew reported strange noises from the engine room.");
                } else {
                    add_event("Crew is excited about the new planet!");
                }

                // Display past events
                printf("Events during your journey:\n");
                for (int i = 0; i < num_events; i++) {
                    printf(" - %s\n", events[i].description);
                }

                // Check crew's mental state 
                if (myShip.crew_status == 1) {
                    printf("Warning: Crew is paranoid! Be careful of every sound!\n");
                }
            }
        } else if (choice == (MAX_PLANETS + 1)) {
            printf("Ship Status: %s, Fuel: %d, Crew Status: %s\n", myShip.name, myShip.fuel_left,
                   myShip.crew_status == 0 ? "Normal" : "Paranoid");
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_ship();
    initialize_planets();
    space_adventure();
    
    printf("Adventure concluded. Safe travels.\n");
    return 0;
}