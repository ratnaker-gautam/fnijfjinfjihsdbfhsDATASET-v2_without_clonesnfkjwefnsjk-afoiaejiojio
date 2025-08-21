//GPT-4o-mini DATASET v1.0 Category: Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENEMIES 5
#define MAX_HEROES 3
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
} Character;

void create_hero(Character *hero, const char *name) {
    strcpy(hero->name, name);
    hero->health = 100;
    hero->attack = rand() % 20 + 5; // Attack value ranging from 5 to 25
}

void create_enemy(Character *enemy) {
    char *enemy_names[] = {"Goblin", "Orc", "Troll", "Vampire", "Dragon"};
    strcpy(enemy->name, enemy_names[rand() % 5]);
    enemy->health = rand() % 50 + 50; // Health ranging from 50 to 100
    enemy->attack = rand() % 15 + 5; // Attack value ranging from 5 to 20
}

void display_character(Character *character) {
    printf("%s - Health: %d, Attack: %d\n", character->name, character->health, character->attack);
}

void battle(Character *hero, Character *enemy) {
    printf("\nHark! A wild %s appears!\n", enemy->name);
    while (hero->health > 0 && enemy->health > 0) {
        // Hero attacks
        printf("%s attacks %s for %d damage!\n", hero->name, enemy->name, hero->attack);
        enemy->health -= hero->attack;
        if (enemy->health <= 0) {
            printf("%s has vanquished the %s!\n", hero->name, enemy->name);
            return;
        }

        // Enemy attacks
        printf("%s strikes back, attacking for %d damage!\n", enemy->name, hero->name, enemy->attack);
        hero->health -= enemy->attack;
        if (hero->health <= 0) {
            printf("%s has been defeated by the %s!\n", hero->name, enemy->name);
            return;
        }

        // Display current status
        display_character(hero);
        display_character(enemy);
        printf("------------------------------------------------\n");
    }
}

int main() {
    srand(time(NULL));
    Character hero;
    Character enemies[MAX_ENEMIES];
    char hero_name[MAX_NAME_LENGTH];

    printf("Enter the name of thy noble hero: ");
    fgets(hero_name, MAX_NAME_LENGTH, stdin);
    hero_name[strcspn(hero_name, "\n")] = 0; // Remove newline character

    create_hero(&hero, hero_name);
    
    for (int i = 0; i < MAX_ENEMIES; i++) {
        create_enemy(&enemies[i]);
        display_character(&enemies[i]);
    }

    for (int i = 0; i < MAX_ENEMIES; i++) {
        battle(&hero, &enemies[i]);
        if (hero.health <= 0) {
            printf("The adventure ends here. Game Over!\n");
            break;
        }
    }

    if (hero.health > 0) {
        printf("\nThy hero emerges victorious!\n");
    }

    printf("Fare thee well, %s. Until we meet again!\n", hero.name);
    return 0;
}