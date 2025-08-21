//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SPACESHIPS 10
#define SYSTEM_NAME_LENGTH 30
#define SHIP_NAME_LENGTH 20

typedef struct {
    char name[SHIP_NAME_LENGTH];
    int speed;
    int fuel;
} Spaceship;

typedef struct {
    char name[SYSTEM_NAME_LENGTH];
    int distance;
} StarSystem;

void initialize_spaceships(Spaceship spaceships[], int count) {
    const char *names[] = {"SS Discovery", "SS Voyager", "SS Endeavor", "SS Serenity", "SS Horizon",
                           "SS Pioneering", "SS Stargazer", "SS Orion", "SS Expedition", "SS Nova"};

    for (int i = 0; i < count; i++) {
        strncpy(spaceships[i].name, names[i], SHIP_NAME_LENGTH);
        spaceships[i].speed = rand() % 100 + 50; // Speed between 50 and 150
        spaceships[i].fuel = rand() % 200 + 100; // Fuel between 100 and 300
    }
}

void initialize_star_systems(StarSystem star_systems[], int count) {
    const char *names[] = {"Aether", "Chronos", "Elysium", "Gaia", "Helios",
                           "Hypnos", "Nebula", "Orionis", "Quasar", "Zephyr"};

    for (int i = 0; i < count; i++) {
        strncpy(star_systems[i].name, names[i], SYSTEM_NAME_LENGTH);
        star_systems[i].distance = rand() % 500 + 100; // Distance between 100 and 600 light years
    }
}

void display_spaceships(const Spaceship spaceships[], int count) {
    printf("\nSpaceships in the fleet:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s | Speed: %d Light-years/hour | Fuel: %d Liters\n", 
               spaceships[i].name, spaceships[i].speed, spaceships[i].fuel);
    }
}

void display_star_systems(const StarSystem star_systems[], int count) {
    printf("\nStar Systems Available:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s | Distance: %d Light-years\n", star_systems[i].name, star_systems[i].distance);
    }
}

void travel(Spaceship *ship, StarSystem *system) {
    if (ship->fuel <= 0) {
        printf("\n%s has no fuel to travel!\n", ship->name);
        return;
    }
    
    int travel_time = (system->distance / ship->speed);
    ship->fuel -= travel_time * 5; // Assuming it consumes 5 liters per hour
    printf("\nTraveling to %s with %s...\n", system->name, ship->name);
    printf("Travel time: %d hours\n", travel_time);
    
    if (ship->fuel < 0) {
        printf("\n%s ran out of fuel during the journey!\n", ship->name);
    } else {
        printf("\nArrived at %s successfully!\n", system->name);
    }
}

int main() {
    srand(time(NULL));
    Spaceship spaceships[MAX_SPACESHIPS];
    StarSystem star_systems[MAX_SPACESHIPS];
    
    initialize_spaceships(spaceships, MAX_SPACESHIPS);
    initialize_star_systems(star_systems, MAX_SPACESHIPS);
    
    display_spaceships(spaceships, MAX_SPACESHIPS);
    display_star_systems(star_systems, MAX_SPACESHIPS);
    
    int choice;
    do {
        printf("\nChoose a spaceship to travel (1-%d) or 0 to exit: ", MAX_SPACESHIPS);
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= MAX_SPACESHIPS) {
            printf("Choose a star system to travel to (1-%d): ", MAX_SPACESHIPS);
            int system_choice;
            scanf("%d", &system_choice);
            
            if (system_choice > 0 && system_choice <= MAX_SPACESHIPS) {
                travel(&spaceships[choice - 1], &star_systems[system_choice - 1]);
            } else {
                printf("Invalid star system choice!\n");
            }
        } else if (choice < 0 || choice > MAX_SPACESHIPS) {
            printf("Invalid spaceship choice!\n");
        }
    } while (choice != 0);
    
    printf("\nThank you for exploring the stars with us!\n");
    return 0;
}