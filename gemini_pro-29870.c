//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: minimalist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    char *name;
    int age;
    int health;
    int attack;
    int defense;
} character;

typedef struct {
    char *name;
    int num_planets;
    character *characters;
} planet;

typedef struct {
    char *name;
    int num_planets;
    planet *planets;
} galaxy;

// Create a character
character create_character(char *name, int age, int health, int attack, int defense) {
    character c;
    c.name = name;
    c.age = age;
    c.health = health;
    c.attack = attack;
    c.defense = defense;
    return c;
}

// Create a planet
planet create_planet(char *name, int num_planets, character *characters) {
    planet p;
    p.name = name;
    p.num_planets = num_planets;
    p.characters = characters;
    return p;
}

// Create a galaxy
galaxy create_galaxy(char *name, int num_planets, planet *planets) {
    galaxy g;
    g.name = name;
    g.num_planets = num_planets;
    g.planets = planets;
    return g;
}

// Print a character
void print_character(character c) {
    printf("Name: %s\n", c.name);
    printf("Age: %d\n", c.age);
    printf("Health: %d\n", c.health);
    printf("Attack: %d\n", c.attack);
    printf("Defense: %d\n", c.defense);
}

// Print a planet
void print_planet(planet p) {
    printf("Name: %s\n", p.name);
    printf("Num planets: %d\n", p.num_planets);
    for (int i = 0; i < p.num_planets; i++) {
        print_character(p.characters[i]);
    }
}

// Print a galaxy
void print_galaxy(galaxy g) {
    printf("Name: %s\n", g.name);
    printf("Num planets: %d\n", g.num_planets);
    for (int i = 0; i < g.num_planets; i++) {
        print_planet(g.planets[i]);
    }
}

// Main function
int main() {
    // Create a character
    character c1 = create_character("Bob", 25, 100, 10, 10);

    // Create a planet
    planet p1 = create_planet("Earth", 1, &c1);

    // Create a galaxy
    galaxy g1 = create_galaxy("Milky Way", 1, &p1);

    // Print the galaxy
    print_galaxy(g1);

    return 0;
}