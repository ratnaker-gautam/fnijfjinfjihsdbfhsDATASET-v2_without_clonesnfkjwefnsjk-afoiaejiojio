//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_ENEMIES 5

typedef struct {
    char name[20];
    int distance;
    int enemy_strength;
} Planet;

typedef struct {
    char name[20];
    int health;
    int attack_power;
} Spaceship;

void initialize_planets(Planet planets[]) {
    const char *names[] = {"Zarconia", "Quasar", "Nebulon", "Vortexia", "Astrobox"};
    for (int i = 0; i < MAX_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distance = rand() % 100 + 50;
        planets[i].enemy_strength = (rand() % 5 + 1) * 20;
    }
}

void display_planets(Planet planets[]) {
    printf("Planets Available for Adventure:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet Name: %s, Distance: %d lightyears, Enemy Strength: %d\n", 
                planets[i].name, planets[i].distance, planets[i].enemy_strength);
    }
}

void spaceship_introduction(Spaceship *spaceship) {
    printf("Enter your Spaceship name: ");
    scanf("%s", spaceship->name);
    spaceship->health = 100;
    spaceship->attack_power = 25;
    printf("Welcome aboard the %s! Your health: %d, Attack Power: %d\n",
           spaceship->name, spaceship->health, spaceship->attack_power);
}

void enemy_encounter(Spaceship *spaceship, Planet *planet) {
    printf("Warning! You've encountered an enemy on %s with strength %d!\n", 
           planet->name, planet->enemy_strength);
    while (spaceship->health > 0 && planet->enemy_strength > 0) {
        printf("Your health: %d | Enemy strength: %d\n", spaceship->health, planet->enemy_strength);
        
        printf("Attack! (1) | Retreat (0): ");
        int action;
        scanf("%d", &action);
        
        if (action == 1) {
            planet->enemy_strength -= spaceship->attack_power;
            printf("You attacked! Enemy strength is now %d.\n", planet->enemy_strength);
        } else {
            printf("You retreated! Better luck next time!\n");
            return;
        }

        if (planet->enemy_strength > 0) {
            spaceship->health -= (rand() % 10 + 1) * 5;
            printf("The enemy retaliated! Your health is now %d.\n", spaceship->health);
        }
    }

    if (spaceship->health <= 0) {
        printf("Your spaceship has been defeated! Game Over.\n");
        exit(0);
    } else {
        printf("Victory! You have defeated the enemy on %s!\n", planet->name);
    }
}

int main() {
    srand(time(NULL));
    
    Planet planets[MAX_PLANETS];
    initialize_planets(planets);
    
    display_planets(planets);
    
    Spaceship player_spaceship;
    spaceship_introduction(&player_spaceship);
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Proceeding to %s...\n", planets[i].name);
        enemy_encounter(&player_spaceship, &planets[i]);
    }

    printf("Congratulations! You've bravely conquered the galaxies!\n");
    
    return 0;
}