//GPT-4o-mini DATASET v1.0 Category: Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_MONSTERS 5
#define MAX_TREASURES 10

typedef struct {
    char name[20];
    int health;
    int attack;
    int defense;
} Character;

typedef struct {
    char name[20];
    int health;
    int attack;
} Monster;

typedef struct {
    char name[20];
    int value;
} Treasure;

void initializeCharacter(Character *hero) {
    sprintf(hero->name, "Brave Warrior");
    hero->health = MAX_HEALTH;
    hero->attack = 20;
    hero->defense = 5;
}

void initializeMonster(Monster *monster, const char *name, int health, int attack) {
    sprintf(monster->name, "%s", name);
    monster->health = health;
    monster->attack = attack;
}

void initializeTreasure(Treasure *treasure, const char *name, int value) {
    sprintf(treasure->name, "%s", name);
    treasure->value = value;
}

void displayStatus(Character hero, Monster monster) {
    printf("\n=== STATUS ===\n");
    printf("Your Health: %d\n", hero.health);
    printf("Monster: %s Health: %d\n", monster.name, monster.health);
}

int attackMonster(Character *hero, Monster *monster) {
    printf("You attack the %s!\n", monster->name);
    monster->health -= hero->attack;
    return monster->health <= 0;
}

int attackHero(Monster *monster, Character *hero) {
    printf("%s attacks you!\n", monster->name);
    int damage = monster->attack - hero->defense;
    if (damage < 0) damage = 0; // Avoid negative damage
    hero->health -= damage;
    return hero->health <= 0;
}

void collectTreasure(Character *hero, Treasure *treasure) {
    printf("You collected %s worth %d gold!\n", treasure->name, treasure->value);
}

void battle(Character *hero, Monster *monster) {
    while (hero->health > 0 && monster->health > 0) {
        displayStatus(*hero, *monster);
        if (attackMonster(hero, monster)) {
            printf("You defeated the %s!\n", monster->name);
            return;
        }
        if (attackHero(monster, hero)) {
            printf("You have been defeated by the %s...\n", monster->name);
            return;
        }
    }
}

void encounterTreasure(Character *hero, Treasure *treasures, int numTreasures) {
    srand(time(0));
    int index = rand() % numTreasures;
    collectTreasure(hero, &treasures[index]);
}

int main() {
    Character hero;
    initializeCharacter(&hero);
    
    Monster monsters[MAX_MONSTERS] = {
        {"Goblin", 30, 10},
        {"Orc", 50, 15},
        {"Troll", 70, 20},
        {"Dragon", 100, 25},
        {"Vampire", 40, 15}
    };
    
    Treasure treasures[MAX_TREASURES] = {
        {"Gold Coin", 10},
        {"Silver Ring", 50},
        {"Emerald", 100},
        {"Potion", 30},
        {"Magic Scroll", 200},
        {"Diamond", 500},
        {"Ruby", 300},
        {"Ancient Coin", 150},
        {"Crown", 400},
        {"Treasure Map", 350}
    };

    printf("Welcome to the Brave Warrior game!\n");
    printf("Your quest begins...\n");

    for (int i = 0; i < MAX_MONSTERS; i++) {
        printf("\nYou encountered a wild %s!\n", monsters[i].name);
        battle(&hero, &monsters[i]);
        if (hero.health <= 0) {
            break;
        }
        encounterTreasure(&hero, treasures, MAX_TREASURES);
    }

    if (hero.health > 0) {
        printf("\nCongratulations! You have completed your quest!\n");
    } else {
        printf("\nGame Over! Try again, brave warrior!\n");
    }

    return 0;
}