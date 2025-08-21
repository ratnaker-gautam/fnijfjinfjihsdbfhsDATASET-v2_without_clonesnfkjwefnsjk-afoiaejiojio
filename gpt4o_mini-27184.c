//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_TREASURE 3

typedef struct {
    char name[30];
    char treasure[MAX_TREASURE][30];
    int dragonStrength;
} Planet;

typedef struct {
    char name[30];
    int health;
    int treasuresFound;
} Player;

void initializePlanets(Planet planets[MAX_PLANETS]) {
    strcpy(planets[0].name, "Thundra");
    strcpy(planets[0].treasure[0], "Golden Chalice");
    strcpy(planets[0].treasure[1], "Enchanted Sword");
    strcpy(planets[0].treasure[2], "Mystical Shield");
    planets[0].dragonStrength = 50;

    strcpy(planets[1].name, "Frostabel");
    strcpy(planets[1].treasure[0], "Crystal Crown");
    strcpy(planets[1].treasure[1], "Frosty Amulet");
    strcpy(planets[1].treasure[2], "Ice Blade");
    planets[1].dragonStrength = 70;

    strcpy(planets[2].name, "Emberland");
    strcpy(planets[2].treasure[0], "Inferno Gem");
    strcpy(planets[2].treasure[1], "Flame Dagger");
    strcpy(planets[2].treasure[2], "Dragon's Claw");
    planets[2].dragonStrength = 80;

    strcpy(planets[3].name, "Earthfall");
    strcpy(planets[3].treasure[0], "Earthstone");
    strcpy(planets[3].treasure[1], "Giant's Ring");
    strcpy(planets[3].treasure[2], "Warrior's Plate");
    planets[3].dragonStrength = 90;

    strcpy(planets[4].name, "Skyhaven");
    strcpy(planets[4].treasure[0], "Sky Lantern");
    strcpy(planets[4].treasure[1], "Wind Whistle");
    strcpy(planets[4].treasure[2], "Feathered Armor");
    planets[4].dragonStrength = 60;
}

void showPlanetInfo(Planet planet) {
    printf("Welcome to the planet of %s!\n", planet.name);
    printf("Treasures available:\n");
    for (int i = 0; i < MAX_TREASURE; i++) {
        printf(" - %s\n", planet.treasure[i]);
    }
    printf("Beware, a fierce dragon roams here with strength: %d\n", planet.dragonStrength);
}

void battleDragon(Player *player, Planet planet) {
    printf("A dragon appears! Prepare for battle!\n");
    while (player->health > 0 && planet.dragonStrength > 0) {
        printf("You attack the dragon!\n");
        planet.dragonStrength -= rand() % 20 + 10; // Random damage to dragon
        printf("The dragon's strength is now: %d\n", planet.dragonStrength);

        printf("The dragon retaliates!\n");
        player->health -= rand() % 15 + 5; // Random damage to player
        printf("Your health is now: %d\n", player->health);
    }

    if (player->health > 0) {
        printf("You have vanquished the dragon!\n");
        player->treasuresFound++;
    } else {
        printf("You have been defeated by the dragon!\n");
    }
}

void explorePlanets(Player *player, Planet planets[MAX_PLANETS]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        showPlanetInfo(planets[i]);
        char choice;
        printf("Do you wish to battle the dragon (y/n)? ");
        scanf(" %c", &choice);
        
        if (choice == 'y') {
            battleDragon(player, planets[i]);
            if (player->health <= 0) break;
        }
        
        char treasureChoice;
        printf("Do you wish to collect treasure (y/n)? ");
        scanf(" %c", &treasureChoice);
        if (treasureChoice == 'y') {
            printf("You found: %s\n", planets[i].treasure[rand() % MAX_TREASURE]);
            player->treasuresFound++;
        }
        
        if (player->health <= 0) break;
    }
}

int main() {
    srand(time(NULL));

    Player player;
    strcpy(player.name, "Knight Galahad");
    player.health = 100;
    player.treasuresFound = 0;

    Planet planets[MAX_PLANETS];
    initializePlanets(planets);

    printf("Greetings, brave warrior %s!\n", player.name);
    printf("You are on a quest to explore distant planets and conquer dragons.\n");

    explorePlanets(&player, planets);

    printf("Your adventure has come to an end.\n");
    printf("You returned with %d treasures!\n", player.treasuresFound);
    printf("Your remaining health is %d.\n", player.health > 0 ? player.health : 0);

    return 0;
}