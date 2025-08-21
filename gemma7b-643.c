//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 10

typedef struct Enemy {
    int health;
    char name[20];
    int x, y;
} Enemy;

Enemy enemies[MAX_ENEMIES];

void initializeEnemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].health = 100;
        strcpy(enemies[i].name, "Goblin");
        enemies[i].x = rand() % 10;
        enemies[i].y = rand() % 10;
    }
}

void battle(Enemy *enemy) {
    printf("You are battling %s!\n", enemy->name);
    printf("Health: %d\n", enemy->health);
    printf("Enter your move (attack/parry/block): ");

    char move = getchar();

    switch (move) {
        case 'a':
            enemy->health -= 20;
            printf("You attacked!\n");
            break;
        case 'p':
            enemy->health -= 10;
            printf("You parried!\n");
            break;
        case 'b':
            printf("You blocked!\n");
            break;
        default:
            printf("Invalid move.\n");
            break;
    }

    if (enemy->health <= 0) {
        printf("You have slain %s!\n", enemy->name);
    } else {
        printf("Enemy is still alive.\n");
    }
}

int main() {
    initializeEnemies();

    for (int i = 0; i < MAX_ENEMIES; i++) {
        battle(&enemies[i]);
    }

    return 0;
}