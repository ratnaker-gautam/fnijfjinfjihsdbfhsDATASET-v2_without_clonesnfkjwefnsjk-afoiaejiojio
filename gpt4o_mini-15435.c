//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_ENEMIES 3
#define MAX_PLAYER_NAME 20

typedef struct {
    char name[30];
    int health;
    int damage;
} Enemy;

typedef struct {
    char name[30];
    int health;
    int fuel;
    int damage;
} Spaceship;

typedef struct {
    char name[30];
    int resources;
} Planet;

void initialize_enemies(Enemy *enemies) {
    const char *enemy_names[] = {"Zorg-Attacker", "Graxor-Slayer", "Xylon-Breaker"};
    for (int i = 0; i < MAX_ENEMIES; i++) {
        strcpy(enemies[i].name, enemy_names[i]);
        enemies[i].health = rand() % 50 + 50; // Random health between 50 and 100
        enemies[i].damage = rand() % 15 + 5; // Random damage between 5 and 20
    }
}

void create_planets(Planet *planets) {
    const char *planet_names[] = {"Luna", "Zeta Prime", "Alpha Centauri", "Betelgeuse", "Triton"};
    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].resources = rand() % 100; // Random resources
    }
}

void display_planets(Planet *planets) {
    printf("Available Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet Name: %s, Resources: %d\n", planets[i].name, planets[i].resources);
    }
}

void battle(Spaceship *player, Enemy *enemy) {
    printf("Battle initiated with %s!\n", enemy->name);
    while (player->health > 0 && enemy->health > 0) {
        enemy->health -= player->damage;
        printf("You hit %s for %d damage! Enemy health is now %d.\n", enemy->name, player->damage, enemy->health);
        if (enemy->health <= 0) {
            printf("You have defeated %s!\n", enemy->name);
            return;
        }
        player->health -= enemy->damage;
        printf("%s hit you for %d damage! Your health is now %d.\n", enemy->name, enemy->damage, player->health);
    }
    printf("You have been defeated by %s. Game Over.\n", enemy->name);
    exit(0);
}

void explore_planet(Spaceship *player, Planet *planet) {
    printf("Exploring %s...\n", planet->name);
    if (planet->resources > 0) {
        player->fuel += planet->resources;
        printf("You have gathered %d resources. Fuel is now: %d.\n", planet->resources, player->fuel);
        planet->resources = 0; // Resources depleted after collecting
    } else {
        printf("No resources left on %s.\n", planet->name);
    }
}

int main() {
    srand(time(NULL));
    
    Spaceship player;
    strcpy(player.name, "Galactic Voyager");
    player.health = 100;
    player.fuel = 50;
    player.damage = 20;

    Enemy enemies[MAX_ENEMIES];
    initialize_enemies(enemies);

    Planet planets[MAX_PLANETS];
    create_planets(planets);

    char choice;
    
    printf("Welcome to Space Adventure!\n");
    printf("Your spaceship: %s\n", player.name);
    printf("Health: %d, Fuel: %d, Damage: %d\n", player.health, player.fuel, player.damage);

    while (1) {
        display_planets(planets);
        
        printf("Choose a planet to explore (1-%d) or 'e' to exit: ", MAX_PLANETS);
        choice = getchar();
        getchar(); // consume newline
        if (choice == 'e') {
            break;
        }
        
        if (choice >= '1' && choice <= '5') {
            int planet_index = choice - '1';
            explore_planet(&player, &planets[planet_index]);

            if (rand() % 2) { // Random chance of encountering an enemy
                int enemy_index = rand() % MAX_ENEMIES;
                battle(&player, &enemies[enemy_index]);
            }
        } else {
            printf("Invalid choice! Try again.\n");
        }
    }

    printf("Thank you for playing Space Adventure!\n");
    return 0;
}