//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 10

typedef struct Enemy {
    char name[20];
    int health;
    int attack;
    int defense;
} Enemy;

void battle(Enemy *enemy) {
    printf("You are battling %s!\n", enemy->name);
    printf("Their health is: %d\n", enemy->health);

    // Attack and defense rolls
    int attack_roll = rand() % enemy->attack;
    int defense_roll = rand() % enemy->defense;

    // Damage dealt
    int damage = attack_roll - defense_roll;

    // Enemy's health update
    enemy->health -= damage;

    // Check if the enemy is still alive
    if (enemy->health > 0) {
        printf("You dealt %d damage. Their health remains at %d.\n", damage, enemy->health);
    } else {
        printf("You have defeated %s!\n", enemy->name);
    }
}

int main() {
    // Create an array of enemies
    Enemy enemies[MAX_ENEMIES];

    // Populate the enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].name[0] = 'A' + i;
        enemies[i].health = 100 + i;
        enemies[i].attack = 15 + i;
        enemies[i].defense = 5 + i;
    }

    // Seed the random number generator
    srand(time(NULL));

    // Battle each enemy
    for (int i = 0; i < MAX_ENEMIES; i++) {
        battle(&enemies[i]);
    }

    return 0;
}