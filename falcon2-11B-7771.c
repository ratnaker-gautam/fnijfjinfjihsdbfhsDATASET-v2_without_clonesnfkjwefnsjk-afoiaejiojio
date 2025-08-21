//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct ship {
    char name[50];
    int health;
    int damage;
    int cargo_capacity;
    int cargo_weight;
    int fuel_capacity;
    int fuel_weight;
    int defense_rating;
    int offense_rating;
} Ship;

typedef struct planet {
    char name[50];
    int radius;
    int gravity;
    int temperature;
    int atmosphere_type;
} Planet;

int main() {
    Ship my_ship = {"The Explorer", 100, 50, 200, 100, 100, 50, 80, 60};
    Planet earth = {"Earth", 6371, 9.8, 14, "oxygen"};
    Planet mars = {"Mars", 3390, 3.72, -60, "carbon dioxide"};

    // Print information about the ship and the planets
    printf("Ship information:\n");
    printf("Name: %s\n", my_ship.name);
    printf("Health: %d\n", my_ship.health);
    printf("Damage: %d\n", my_ship.damage);
    printf("Cargo capacity: %d\n", my_ship.cargo_capacity);
    printf("Fuel capacity: %d\n", my_ship.fuel_capacity);
    printf("Defense rating: %d\n", my_ship.defense_rating);
    printf("Offense rating: %d\n\n", my_ship.offense_rating);

    printf("Planet information:\n");
    printf("Name: %s\n", earth.name);
    printf("Radius: %d\n", earth.radius);
    printf("Gravity: %d\n", earth.gravity);
    printf("Temperature: %d\n", earth.temperature);
    printf("Atmosphere type: %s\n\n", earth.atmosphere_type);

    printf("Planet information:\n");
    printf("Name: %s\n", mars.name);
    printf("Radius: %d\n", mars.radius);
    printf("Gravity: %d\n", mars.gravity);
    printf("Temperature: %d\n", mars.temperature);
    printf("Atmosphere type: %s\n\n", mars.atmosphere_type);

    // Print the combined information of the ship and the planets
    printf("Combined information:\n");
    printf("Ship: %s\n", my_ship.name);
    printf("Health: %d\n", my_ship.health);
    printf("Damage: %d\n", my_ship.damage);
    printf("Cargo capacity: %d\n", my_ship.cargo_capacity);
    printf("Fuel capacity: %d\n", my_ship.fuel_capacity);
    printf("Defense rating: %d\n", my_ship.defense_rating);
    printf("Offense rating: %d\n\n", my_ship.offense_rating);

    printf("Planet: Earth\n");
    printf("Radius: %d\n", earth.radius);
    printf("Gravity: %d\n", earth.gravity);
    printf("Temperature: %d\n", earth.temperature);
    printf("Atmosphere type: %s\n\n", earth.atmosphere_type);

    printf("Planet: Mars\n");
    printf("Radius: %d\n", mars.radius);
    printf("Gravity: %d\n", mars.gravity);
    printf("Temperature: %d\n", mars.temperature);
    printf("Atmosphere type: %s\n", mars.atmosphere_type);

    return 0;
}