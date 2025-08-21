//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SHIPS 5
#define MAX_PLANETS 3
#define PLANET_SIZE 10

typedef struct {
    char name[20];
    int x, y;
    int resources;
} Planet;

typedef struct {
    char name[20];
    int fuel;
    int health;
    int x, y;
} Spaceship;

void initialize_planets(Planet planets[], int size) {
    char *planet_names[] = {"Zarkon", "Glipnor", "Trexus"};
    
    for (int i = 0; i < size; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", planet_names[i]);
        planets[i].x = rand() % PLANET_SIZE;
        planets[i].y = rand() % PLANET_SIZE;
        planets[i].resources = rand() % 100;
    }
}

void initialize_spaceships(Spaceship ships[], int size) {
    char *ship_names[] = {"Falcon", "Star Destroyer", "Venator", "X-Wing", "TIE Fighter"};

    for (int i = 0; i < size; i++) {
        snprintf(ships[i].name, sizeof(ships[i].name), "%s", ship_names[i]);
        ships[i].fuel = 100;
        ships[i].health = 100;
        ships[i].x = rand() % PLANET_SIZE;
        ships[i].y = rand() % PLANET_SIZE;
    }
}

void display_status(Spaceship ships[], int ship_count) {
    printf("\n--- Spaceship Status ---\n");
    for (int i = 0; i < ship_count; i++) {
        printf("Name: %s | Fuel: %d | Health: %d | Position: (%d, %d)\n", 
               ships[i].name, ships[i].fuel, ships[i].health, ships[i].x, ships[i].y);
    }
}

void display_planets(Planet planets[], int planet_count) {
    printf("\n--- Planet Coordinates ---\n");
    for (int i = 0; i < planet_count; i++) {
        printf("Planet: %s | Position: (%d, %d) | Resources: %d\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].resources);
    }
}

void move_spaceship(Spaceship *ship, int dx, int dy) {
    if (ship->fuel <= 0) {
        printf("Not enough fuel to move!\n");
        return;
    }

    ship->x += dx;
    ship->y += dy;
    ship->fuel -= 10; // Deduct fuel for movement
}

void explore_planet(Spaceship *ship, Planet *planet) {
    if (ship->x == planet->x && ship->y == planet->y) {
        printf("%s exploring planet %s...\n", ship->name, planet->name);
        ship->health += planet->resources; // Getting resources
        planet->resources = 0; // Resources consumed
        printf("Resources acquired: %d. Health restored: %d\n", planet->resources, ship->health);
    } else {
        printf("%s is not at the planet's location!\n", ship->name);
    }
}

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];
    
    initialize_planets(planets, MAX_PLANETS);
    initialize_spaceships(ships, MAX_SHIPS);
    
    char command;
    int ship_index, dx, dy;
    
    while (1) {
        display_planets(planets, MAX_PLANETS);
        display_status(ships, MAX_SHIPS);

        printf("\nCommands:\n");
        printf("1. Move Ship\n");
        printf("2. Explore Planet\n");
        printf("3. Exit\n");
        printf("Enter command: ");
        
        command = getchar();
        getchar(); // consume newline character

        switch (command) {
            case '1':
                printf("Select ship (0 to %d): ", MAX_SHIPS - 1);
                scanf("%d", &ship_index);
                printf("Move by (dx, dy): ");
                scanf("%d %d", &dx, &dy);
                move_spaceship(&ships[ship_index], dx, dy);
                break;

            case '2':
                printf("Select ship (0 to %d): ", MAX_SHIPS - 1);
                scanf("%d", &ship_index);
                printf("Select planet (0 to %d): ", MAX_PLANETS - 1);
                int planet_index;
                scanf("%d", &planet_index);
                explore_planet(&ships[ship_index], &planets[planet_index]);
                break;

            case '3':
                printf("Exiting the Space Adventure!\n");
                return 0;

            default:
                printf("Invalid Command!\n");
                break;
        }
    }

    return 0;
}