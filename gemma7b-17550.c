//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMY_COUNT 10
#define MAX_BULLET_COUNT 20

typedef struct Enemy {
    int health;
    int armor;
    char name[20];
} Enemy;

typedef struct Bullet {
    int damage;
    int velocity;
    char direction;
} Bullet;

Enemy enemies[MAX_ENEMY_COUNT];
Bullet bullets[MAX_BULLET_COUNT];

void initialize_enemies() {
    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        enemies[i].health = rand() % 100 + 1;
        enemies[i].armor = rand() % 20 + 1;
        strcpy(enemies[i].name, "Enemy ");
    }
}

void initialize_bullets() {
    for (int i = 0; i < MAX_BULLET_COUNT; i++) {
        bullets[i].damage = rand() % 20 + 1;
        bullets[i].velocity = rand() % 5 + 1;
        bullets[i].direction = 'a' + rand() % 4;
    }
}

void shoot_bullet() {
    int bullet_index = -1;
    for (int i = 0; i < MAX_BULLET_COUNT; i++) {
        if (bullets[i].direction == ' ' && bullets[i].velocity == 0) {
            bullet_index = i;
            break;
        }
    }

    if (bullet_index != -1) {
        bullets[bullet_index].direction = 'a' + rand() % 4;
        bullets[bullet_index].velocity = rand() % 5 + 1;
    }
}

void update_enemies() {
    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        enemies[i].health--;
        if (enemies[i].health <= 0) {
            enemies[i].health = 0;
        }
    }
}

void main() {
    initialize_enemies();
    initialize_bullets();

    while (1) {
        shoot_bullet();
        update_enemies();

        if (enemies[0].health == 0) {
            printf("You win!");
            break;
        }

        printf("Current enemies:");
        for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
            printf(" %s (health: %d)", enemies[i].name, enemies[i].health);
        }

        printf("\n");
        printf("Press any key to continue...");
        getchar();
    }
}