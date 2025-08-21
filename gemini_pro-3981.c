//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STARS 10000000
#define MAX_PLANETS 1000
#define MAX_LIFE_FORMS 100
#define MAX_INTELLIGENT_LIFE 10
#define MAX_ALIENS 1

typedef struct {
    int x;
    int y;
    int z;
} Vector3D;

typedef struct {
    double mass;
    double radius;
    double distance_from_sun;
    Vector3D position;
} Star;

typedef struct {
    double mass;
    double radius;
    double distance_from_parent;
    Vector3D position;
    Star* parent;
} Planet;

typedef struct {
    int species;
    double intelligence;
    Planet* home_planet;
} LifeForm;

typedef struct {
    int species;
    Planet* home_planet;
} Alien;

double calculate_star_mass(double radius) {
    return 1e30 * pow(radius / 1e6, 3.5);
}

double calculate_star_temperature(double mass) {
    return 5778 * pow(mass / 1.989e30, 0.25);
}

double calculate_habitable_zone_inner_radius(double star_mass) {
    return 0.7 * pow(star_mass / 1.989e30, 0.5);
}

double calculate_habitable_zone_outer_radius(double star_mass) {
    return 1.5 * pow(star_mass / 1.989e30, 0.5);
}

int main() {
    int i, j, k;
    double total_mass = 0;
    double total_radius = 0;
    double total_distance_from_sun = 0;
    double habitable_zone_inner_radius, habitable_zone_outer_radius, habitable_zone_width;
    double probability_of_life, probability_of_intelligent_life, probability_of_aliens;
    Star stars[MAX_STARS];
    Planet planets[MAX_PLANETS];
    LifeForm life_forms[MAX_LIFE_FORMS];
    Alien aliens[MAX_ALIENS];

    // Generate star data
    for (i = 0; i < MAX_STARS; i++) {
        stars[i].mass = calculate_star_mass(1e6 * (i + 1));
        stars[i].radius = 1e6 * (i + 1);
        stars[i].distance_from_sun = 1e12 * (i + 1);
        stars[i].position.x = 0;
        stars[i].position.y = 0;
        stars[i].position.z = 0;

        total_mass += stars[i].mass;
        total_radius += stars[i].radius;
        total_distance_from_sun += stars[i].distance_from_sun;
    }

    // Generate planet data
    for (i = 0; i < MAX_PLANETS; i++) {
        planets[i].mass = 1e24 * (i + 1);
        planets[i].radius = 1e6 * (i + 1);
        planets[i].distance_from_parent = 1e10 * (i + 1);
        planets[i].position.x = 0;
        planets[i].position.y = 0;
        planets[i].position.z = 0;
        planets[i].parent = &stars[i % MAX_STARS];
    }

    // Generate life form data
    for (i = 0; i < MAX_LIFE_FORMS; i++) {
        life_forms[i].species = i + 1;
        life_forms[i].intelligence = 0.0;
        life_forms[i].home_planet = &planets[i % MAX_PLANETS];
    }

    // Generate alien data
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].species = i + 1;
        aliens[i].home_planet = &planets[i % MAX_PLANETS];
    }

    // Calculate habitable zone radii
    habitable_zone_inner_radius = calculate_habitable_zone_inner_radius(total_mass);
    habitable_zone_outer_radius = calculate_habitable_zone_outer_radius(total_mass);
    habitable_zone_width = habitable_zone_outer_radius - habitable_zone_inner_radius;

    // Calculate probability of life
    probability_of_life = 0.5;

    // Calculate probability of intelligent life
    probability_of_intelligent_life = 0.1;

    // Calculate probability of aliens
    probability_of_aliens = probability_of_life * probability_of_intelligent_life;

    // Print results
    printf("Total mass: %.2e kg\n", total_mass);
    printf("Total radius: %.2e km\n", total_radius);
    printf("Total distance from sun: %.2e km\n", total_distance_from_sun);
    printf("Habitable zone inner radius: %.2e km\n", habitable_zone_inner_radius);
    printf("Habitable zone outer radius: %.2e km\n", habitable_zone_outer_radius);
    printf("Habitable zone width: %.2e km\n", habitable_zone_width);
    printf("Probability of life: %.2f\n", probability_of_life);
    printf("Probability of intelligent life: %.2f\n", probability_of_intelligent_life);
    printf("Probability of aliens: %.2f\n", probability_of_aliens);
    return 0;
}