//Falcon-180B DATASET v1.0 Category: Educational ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 10
#define MAX_HEROES 4

typedef struct {
    int health;
    int attack;
} Character;

void generateEnemies(Character enemies[], int numEnemies) {
    srand(time(NULL));
    for (int i = 0; i < numEnemies; i++) {
        enemies[i].health = rand() % 50 + 1;
        enemies[i].attack = rand() % 20 + 1;
    }
}

void generateHeroes(Character heroes[], int numHeroes) {
    for (int i = 0; i < numHeroes; i++) {
        heroes[i].health = 100;
        heroes[i].attack = 10;
    }
}

void printEnemy(const Character* enemy) {
    printf("Enemy: Health %d, Attack %d\n", enemy->health, enemy->attack);
}

void printHero(const Character* hero) {
    printf("Hero: Health %d, Attack %d\n", hero->health, hero->attack);
}

int main() {
    Character enemies[MAX_ENEMIES];
    Character heroes[MAX_HEROES];

    generateEnemies(enemies, MAX_ENEMIES);
    generateHeroes(heroes, MAX_HEROES);

    printf("The kingdom is under attack by %d evil enemies!\n", MAX_ENEMIES);
    printf("Our brave heroes must defend the realm:\n");

    for (int i = 0; i < MAX_HEROES; i++) {
        printHero(heroes + i);
    }

    int numEnemiesLeft = MAX_ENEMIES;
    while (numEnemiesLeft > 0) {
        for (int i = 0; i < MAX_HEROES; i++) {
            if (heroes[i].health > 0) {
                for (int j = 0; j < numEnemiesLeft; j++) {
                    if (enemies[j].health > 0) {
                        int heroAttack = heroes[i].attack;
                        int enemyAttack = enemies[j].attack;
                        int heroHealth = heroes[i].health;
                        int enemyHealth = enemies[j].health;

                        if (heroAttack > enemyAttack) {
                            enemyHealth -= heroAttack;
                        } else if (enemyAttack > heroAttack) {
                            heroHealth -= enemyAttack;
                        } else {
                            heroHealth -= enemyAttack;
                            enemyHealth -= heroAttack;
                        }

                        if (heroHealth <= 0) {
                            printf("Hero %d has fallen in battle!\n", i + 1);
                            heroes[i].health = 0;
                            break;
                        } else if (enemyHealth <= 0) {
                            printf("Enemy %d has been vanquished!\n", j + 1);
                            enemies[j].health = 0;
                            numEnemiesLeft--;
                        }
                    }
                }
            }
        }
    }

    if (numEnemiesLeft == 0) {
        printf("The heroes have saved the kingdom!\n");
    } else {
        printf("The enemies have conquered the realm...\n");
    }

    return 0;
}