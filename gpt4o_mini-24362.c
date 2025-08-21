//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_CARGO 10
#define MAX_NAME_LENGTH 20
#define MAX_PLANETS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    float wealth;
} Cargo;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distance; // Distance from home planet
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Cargo cargo[MAX_CARGO];
    int cargo_count;
    float fuel;
    float max_fuel;
    int paranoid_mode; // Is the ship in paranoid mode?
} Spaceship;

void initialize_spaceship(Spaceship *ship, const char *name) {
    strncpy(ship->name, name, MAX_NAME_LENGTH);
    ship->cargo_count = 0;
    ship->fuel = 100.0;
    ship->max_fuel = 100.0;
    ship->paranoid_mode = 0;
}

void initialize_planets(Planet planets[]) {
    const char *names[MAX_PLANETS] = {"Zartron", "Nebulos", "Quintara", "Gorgon", "Flectra"};
    for (int i = 0; i < MAX_PLANETS; i++) {
        strncpy(planets[i].name, names[i], MAX_NAME_LENGTH);
        planets[i].distance = (i + 1) * 50.0; // Arbitrary distances
    }
}

void add_cargo(Spaceship *ship, const char *cargo_name, float wealth) {
    if (ship->cargo_count < MAX_CARGO) {
        Cargo new_cargo;
        strncpy(new_cargo.name, cargo_name, MAX_NAME_LENGTH);
        new_cargo.wealth = wealth;
        ship->cargo[ship->cargo_count] = new_cargo;
        ship->cargo_count++;
        printf("Added cargo: %s worth %.2f\n", new_cargo.name, new_cargo.wealth);
    } else {
        printf("Cargo hold is full! Can't add more cargo.\n");
    }
}

void engage_paranoid_mode(Spaceship *ship) {
    ship->paranoid_mode = 1;
    printf("Paranoid mode engaged! Stay alert!\n");
}

void disengage_paranoid_mode(Spaceship *ship) {
    ship->paranoid_mode = 0;
    printf("Paranoid mode disengaged. Relax...\n");
}

void travel_to_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel <= 0) {
        printf("Out of fuel! Cannot travel!\n");
        return;
    }

    printf("Traveling to %s...\n", planet->name);
    sleep(1); // Simulate travel time
    ship->fuel -= 20; // Arbitrary fuel cost for travel
    printf("Arrived at %s! Remaining fuel: %.2f\n", planet->name, ship->fuel);

    if (ship->paranoid_mode) {
        printf("Feeling paranoid... scanning for threats...\n");
        // Random paranoia event simulation
        if (rand() % 10 < 3) {
            printf("Alert! Unknown ship detected! Prepare for evasive action!\n");
        }
    }
}

void refuel(Spaceship *ship) {
    if (ship->fuel < ship->max_fuel) {
        ship->fuel = ship->max_fuel;
        printf("Refueled spaceship to maximum capacity: %.2f\n", ship->fuel);
    } else {
        printf("Fuel tank is already full!\n");
    }
}

void display_status(Spaceship *ship) {
    printf("Spaceship: %s\n", ship->name);
    printf("Cargo Hold: %d/%d\n", ship->cargo_count, MAX_CARGO);
    printf("Current Fuel: %.2f/%.2f\n", ship->fuel, ship->max_fuel);
    printf("Paranoid Mode: %s\n", ship->paranoid_mode ? "Engaged" : "Disengaged");
}

int main() {
    srand(time(NULL)); // Seed for random paranoia events
    Spaceship myShip;
    Planet planets[MAX_PLANETS];

    initialize_spaceship(&myShip, "SS Paranoia");
    initialize_planets(planets);

    printf("Welcome to the Space Adventure!\n");
    char input[100];
    
    while (1) {
        display_status(&myShip);
        printf("Enter command: (travel/refuel/add_cargo/toggle_paranoia/status/exit)\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        
        if (strcmp(input, "travel") == 0) {
            for (int i = 0; i < MAX_PLANETS; i++) {
                printf("%d: %s (Distance: %.2f)\n", i + 1, planets[i].name, planets[i].distance);
            }
            printf("Choose a planet: ");
            int choice;
            scanf("%d", &choice);
            getchar(); // Consume newline
            if (choice > 0 && choice <= MAX_PLANETS) {
                travel_to_planet(&myShip, &planets[choice - 1]);
            } else {
                printf("Invalid choice!\n");
            }
        } else if (strcmp(input, "refuel") == 0) {
            refuel(&myShip);
        } else if (strcmp(input, "add_cargo") == 0) {
            char cargo_name[MAX_NAME_LENGTH];
            float cargo_wealth;
            printf("Enter cargo name: ");
            scanf("%s", cargo_name);
            printf("Enter cargo wealth: ");
            scanf("%f", &cargo_wealth);
            getchar(); // Consume newline
            add_cargo(&myShip, cargo_name, cargo_wealth);
        } else if (strcmp(input, "toggle_paranoia") == 0) {
            if (myShip.paranoid_mode) {
                disengage_paranoid_mode(&myShip);
            } else {
                engage_paranoid_mode(&myShip);
            }
        } else if (strcmp(input, "status") == 0) {
            display_status(&myShip);
        } else if (strcmp(input, "exit") == 0) {
            printf("Exiting the space adventure. Stay vigilant!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }

    return 0;
}