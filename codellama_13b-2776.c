//Code Llama-13B DATASET v1.0 Category: Terminal Based Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_HEALTH 100
#define MAX_ENEMIES 10
#define MAX_POTIONS 5

typedef struct {
    int health;
    int damage;
} Enemy;

void init_enemies(Enemy enemies[], int num_enemies) {
    for (int i = 0; i < num_enemies; i++) {
        enemies[i].health = rand() % 10 + 1;
        enemies[i].damage = rand() % 5 + 1;
    }
}

void print_enemies(Enemy enemies[], int num_enemies) {
    for (int i = 0; i < num_enemies; i++) {
        printf("Enemy %d: Health = %d, Damage = %d\n", i + 1, enemies[i].health, enemies[i].damage);
    }
}

int main() {
    srand(time(NULL));

    Enemy enemies[MAX_ENEMIES];
    init_enemies(enemies, MAX_ENEMIES);
    print_enemies(enemies, MAX_ENEMIES);

    int health = MAX_HEALTH;
    int potions = MAX_POTIONS;

    while (1) {
        printf("You have %d health and %d potions\n", health, potions);
        printf("Enemies:\n");
        print_enemies(enemies, MAX_ENEMIES);
        printf("What would you like to do?\n");
        printf("1. Attack\n2. Use potion\n3. Flee\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                for (int i = 0; i < MAX_ENEMIES; i++) {
                    if (enemies[i].health > 0) {
                        health -= enemies[i].damage;
                    }
                }
                break;
            case 2:
                if (potions > 0) {
                    health += 20;
                    potions--;
                }
                break;
            case 3:
                exit(0);
                break;
            default:
                printf("Invalid choice\n");
        }
        if (health <= 0) {
            printf("You died!\n");
            exit(1);
        }
        printf("\n");
    }

    return 0;
}