//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef struct {
    int health;
    int energy;
    int armor;
    int weapons;
} Player;

typedef struct {
    int x;
    int y;
    int z;
} Position;

typedef struct {
    int type;
    int damage;
    int range;
    int reload;
} Weapon;

typedef struct {
    char name[50];
    int level;
    int experience;
    int money;
} Planet;

typedef struct {
    char name[50];
    int faction;
    int allegiance;
    int enemies;
} Faction;

Player createPlayer(int health, int energy, int armor, int weapons) {
    Player player;
    player.health = health;
    player.energy = energy;
    player.armor = armor;
    player.weapons = weapons;
    return player;
}

Player createEnemy(int health, int energy, int armor, int weapons) {
    Player player;
    player.health = health;
    player.energy = energy;
    player.armor = armor;
    player.weapons = weapons;
    return player;
}

void printPlayerStats(Player player) {
    printf("Health: %d\n", player.health);
    printf("Energy: %d\n", player.energy);
    printf("Armor: %d\n", player.armor);
    printf("Weapons: %d\n", player.weapons);
}

void printEnemyStats(Player player) {
    printf("Health: %d\n", player.health);
    printf("Energy: %d\n", player.energy);
    printf("Armor: %d\n", player.armor);
    printf("Weapons: %d\n", player.weapons);
}

void printPlanetStats(Planet planet) {
    printf("Name: %s\n", planet.name);
    printf("Level: %d\n", planet.level);
    printf("Experience: %d\n", planet.experience);
    printf("Money: %d\n", planet.money);
}

void printFactionStats(Faction faction) {
    printf("Name: %s\n", faction.name);
    printf("Faction: %d\n", faction.faction);
    printf("Allegiance: %d\n", faction.allegiance);
    printf("Enemies: %d\n", faction.enemies);
}

int main() {
    Player player = createPlayer(100, 50, 10, 5);
    Player enemy = createEnemy(80, 30, 5, 3);

    printPlayerStats(player);
    printEnemyStats(enemy);

    Planet earth = {
       .name = "Earth",
       .level = 1,
       .experience = 0,
       .money = 1000
    };

    printPlanetStats(earth);

    Faction federation = {
       .name = "Federation",
       .faction = 1,
       .allegiance = 0,
       .enemies = 2
    };

    printFactionStats(federation);

    return 0;
}