//GPT-4o-mini DATASET v1.0 Category: Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_HEROES 5

typedef struct {
    char name[30];
    int health;
    int damage;
    int defense;
} Hero;

typedef struct {
    char name[30];
    int health;
    int damage;
} Monster;

void initializeHero(Hero *hero, const char *name, int health, int damage, int defense) {
    strncpy(hero->name, name, sizeof(hero->name));
    hero->health = health;
    hero->damage = damage;
    hero->defense = defense;
}

void initializeMonster(Monster *monster, const char *name, int health, int damage) {
    strncpy(monster->name, name, sizeof(monster->name));
    monster->health = health;
    monster->damage = damage;
}

int calculateDamage(int attackDamage, int defense) {
    return attackDamage > defense ? attackDamage - defense : 0;
}

void heroAttack(Hero *hero, Monster *monster) {
    int damageDealt = calculateDamage(hero->damage, 0);
    monster->health -= damageDealt;
    printf("%s attacks %s dealing %d damage!\n", hero->name, monster->name, damageDealt);
}

void monsterAttack(Monster *monster, Hero *hero) {
    int damageDealt = calculateDamage(monster->damage, hero->defense);
    hero->health -= damageDealt;
    printf("%s attacks %s dealing %d damage!\n", monster->name, hero->name, damageDealt);
}

void displayStatus(Hero *hero, Monster *monster) {
    printf("\n=== Current Status ===\n");
    printf("%s - Health: %d/%d\n", hero->name, hero->health, MAX_HEALTH);
    printf("%s - Health: %d\n", monster->name, monster->health);
    printf("=======================\n");
}

int main() {
    Hero heroes[MAX_HEROES];
    Monster monster;
    char input[10];
    srand(time(NULL));

    // Initialize Heroes
    initializeHero(&heroes[0], "Sir Galahad", MAX_HEALTH, 20, 5);
    initializeHero(&heroes[1], "Lady Lancelot", MAX_HEALTH, 18, 7);
    initializeHero(&heroes[2], "Mage Merlin", MAX_HEALTH, 15, 3);
    initializeHero(&heroes[3], "Archer Elwyn", MAX_HEALTH, 17, 4);
    initializeHero(&heroes[4], "Knight Percival", MAX_HEALTH, 22, 6);

    // Initialize Monster
    initializeMonster(&monster, "Dragon Smaug", 80, 25);

    printf("A fearsome battle begins against the %s!\n", monster.name);

    while (monster.health > 0) {
        int choice;
        printf("\nChoose your hero:\n");
        for (int i = 0; i < MAX_HEROES; i++) {
            if (heroes[i].health > 0) {
                printf("%d. %s (Health: %d)\n", i + 1, heroes[i].name, heroes[i].health);
            }
        }

        printf("Select hero (1-%d): ", MAX_HEROES);
        scanf("%d", &choice);
        choice--; // Adjust for 0-based index

        if (choice < 0 || choice >= MAX_HEROES || heroes[choice].health <= 0) {
            printf("Invalid choice or hero is defeated! Choose again.\n");
            continue;
        }

        // Hero attacks Monster
        heroAttack(&heroes[choice], &monster);
        displayStatus(&heroes[choice], &monster);

        if (monster.health <= 0) {
            printf("%s has slain the %s! Victory!\n", heroes[choice].name, monster.name);
            break;
        }

        // Monster attacks Hero
        monsterAttack(&monster, &heroes[choice]);
        displayStatus(&heroes[choice], &monster);

        if (heroes[choice].health <= 0) {
            printf("%s has fallen in battle!\n", heroes[choice].name);
        }
    }

    printf("Game Over! The battle is complete.\n");
    return 0;
}