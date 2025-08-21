//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENEMIES 3
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack_power;
} Character;

typedef struct {
    Character enemies[MAX_ENEMIES];
    int count;
} EnemyGroup;

void initialize_character(Character *character, const char *name, int health, int attack_power) {
    strncpy(character->name, name, MAX_NAME_LENGTH);
    character->health = health;
    character->attack_power = attack_power;
}

void initialize_enemy_group(EnemyGroup *group) {
    group->count = 0;
    
    initialize_character(&group->enemies[group->count++], "Space Dragon", 50, 10);
    initialize_character(&group->enemies[group->count++], "Galactic Knight", 40, 12);
    initialize_character(&group->enemies[group->count++], "Alien Sorcerer", 30, 15);
}

void display_character(Character *character) {
    printf("%s - Health: %d, Attack Power: %d\n", character->name, character->health, character->attack_power);
}

void engage_battle(Character *hero, EnemyGroup *enemies) {
    printf("A wild battle begins!\n");

    for (int i = 0; i < enemies->count; i++) {
        while (hero->health > 0 && enemies->enemies[i].health > 0) {
            // Hero's turn
            printf("%s attacks %s!\n", hero->name, enemies->enemies[i].name);
            enemies->enemies[i].health -= hero->attack_power;
            printf("%s's health: %d\n", enemies->enemies[i].name, enemies->enemies[i].health);

            if (enemies->enemies[i].health <= 0) {
                printf("%s has been defeated!\n", enemies->enemies[i].name);
                break;
            }

            // Enemy's turn
            printf("%s attacks %s!\n", enemies->enemies[i].name, hero->name);
            hero->health -= enemies->enemies[i].attack_power;
            printf("%s's health: %d\n", hero->name, hero->health);
        }

        if (hero->health <= 0) {
            printf("%s has been defeated! The adventure ends here.\n", hero->name);
            return;
        }
    }

    printf("All enemies defeated! You are victorious!\n");
}

int main() {
    srand(time(NULL)); // Seed for randomness

    Character hero;
    initialize_character(&hero, "Sir Galahad", 100, 20);

    EnemyGroup enemy_group;
    initialize_enemy_group(&enemy_group);

    printf("Welcome to the Space Adventure of Medieval Resistance!\n");
    printf("Your brave knight, %s, has embarked on a quest to defeat evil forces in the galaxy!\n", hero.name);

    printf("\nBattle Preparation:\n");
    display_character(&hero);
    printf("Enemies encountered:\n");
    
    for (int i = 0; i < enemy_group.count; i++) {
        display_character(&enemy_group.enemies[i]);
    }

    engage_battle(&hero, &enemy_group);

    return 0;
}