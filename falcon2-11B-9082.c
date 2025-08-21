//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[20];
    int health;
    int strength;
    int intelligence;
    int agility;
} Player;

typedef struct {
    char name[20];
    int health;
    int strength;
    int intelligence;
    int agility;
} Enemy;

Player player;
Enemy enemy;

void print_player_stats() {
    printf("Player Name: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Strength: %d\n", player.strength);
    printf("Intelligence: %d\n", player.intelligence);
    printf("Agility: %d\n", player.agility);
}

void print_enemy_stats() {
    printf("Enemy Name: %s\n", enemy.name);
    printf("Health: %d\n", enemy.health);
    printf("Strength: %d\n", enemy.strength);
    printf("Intelligence: %d\n", enemy.intelligence);
    printf("Agility: %d\n", enemy.agility);
}

void generate_player_stats() {
    srand(time(NULL));
    player.health = rand() % 100 + 1;
    player.strength = rand() % 10 + 1;
    player.intelligence = rand() % 10 + 1;
    player.agility = rand() % 10 + 1;
}

void generate_enemy_stats() {
    srand(time(NULL));
    enemy.health = rand() % 100 + 1;
    enemy.strength = rand() % 10 + 1;
    enemy.intelligence = rand() % 10 + 1;
    enemy.agility = rand() % 10 + 1;
}

int main() {
    printf("Welcome to the peaceful Rogue-like game!\n");

    generate_player_stats();
    generate_enemy_stats();

    printf("Player Stats:\n");
    print_player_stats();

    printf("Enemy Stats:\n");
    print_enemy_stats();

    printf("Battle begins!\n");

    // Your code here to implement the game logic and combat

    printf("Game over!\n");

    return 0;
}