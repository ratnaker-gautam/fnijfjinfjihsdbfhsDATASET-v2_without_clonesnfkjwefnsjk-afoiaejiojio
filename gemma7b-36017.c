//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMY 5

typedef struct Enemy {
    char name[20];
    int health;
    int attack;
    int defense;
} Enemy;

Enemy enemies[MAX_ENEMY];

void initializeEnemies() {
    for (int i = 0; i < MAX_ENEMY; i++) {
        enemies[i].name[0] = '\0';
        enemies[i].health = 100;
        enemies[i].attack = rand() % 10 + 1;
        enemies[i].defense = rand() % 10 + 1;
    }
}

void battle(Enemy* enemy) {
    printf("You encounter a menacing %s!\n", enemy->name);
    printf("Its health is at %d.\n", enemy->health);

    int attack_roll = rand() % 20 + 1;
    int damage = attack_roll - enemy->defense;

    if (damage > 0) {
        enemy->health -= damage;
        printf("You dealt %d damage to the %s.\n", damage, enemy->name);
    } else {
        printf("Your attack was unsuccessful.\n");
    }

    if (enemy->health <= 0) {
        printf("The %s has been defeated!\n", enemy->name);
    } else {
        printf("The %s is still fighting.\n", enemy->name);
    }
}

int main() {
    initializeEnemies();

    for (int i = 0; i < MAX_ENEMY; i++) {
        battle(&enemies[i]);
    }

    return 0;
}