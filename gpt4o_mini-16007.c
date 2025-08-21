//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_ENEMIES 5
#define DUNGEON_SIZE 10

typedef struct {
    int id;
    int health;
    int damage;
    int alive;
} Enemy;

typedef struct {
    int id;
    int health;
    int damage;
} Player;

Enemy enemies[MAX_ENEMIES];
Player player;

void *enemy_behavior(void *arg) {
    Enemy *enemy = (Enemy *)arg;
    
    while (enemy->alive) {
        sleep(rand() % 5 + 1);  // Random delay to simulate enemy behavior
        if (player.health > 0) {
            printf("Enemy %d attacks! It deals %d damage.\n", enemy->id, enemy->damage);
            player.health -= enemy->damage;
            printf("Player has %d health remaining.\n", player.health);
            if (player.health <= 0) {
                printf("Player has been defeated by enemy %d!\n", enemy->id);
                enemy->alive = 0;  // Stop the enemy behavior
                break;
            }
        }
    }
    return NULL;
}

void init_enemies() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].id = i + 1;
        enemies[i].health = rand() % 50 + 50; // 50 to 100 health
        enemies[i].damage = rand() % 10 + 5; // 5 to 15 damage
        enemies[i].alive = 1;
        pthread_t thread;
        pthread_create(&thread, NULL, enemy_behavior, &enemies[i]);
    }
}

void print_status() {
    printf("Player Health: %d\n", player.health);
    printf("Enemies:\n");
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            printf("Enemy %d -- Health: %d\n", enemies[i].id, enemies[i].health);
        }
    }
    printf("\n");
}

void attack_enemy(int enemy_id) {
    if (enemies[enemy_id - 1].alive) {
        enemies[enemy_id - 1].health -= player.damage;
        printf("You attack enemy %d for %d damage!\n", enemy_id, player.damage);
        if (enemies[enemy_id - 1].health <= 0) {
            printf("Enemy %d has been defeated!\n", enemy_id);
            enemies[enemy_id - 1].alive = 0;
        }
    } else {
        printf("Enemy %d is already defeated!\n", enemy_id);
    }
}

void rest() {
    player.health += 20;
    printf("You rest and regain 20 health. Current health: %d\n", player.health);
}

int main() {
    player.id = 1;
    player.health = 100;
    player.damage = 15;

    init_enemies();
    
    char command[100];
    printf("Welcome to the Dungeon Adventure!\n");
    
    while (player.health > 0) {
        print_status();
        printf("Enter command (attack <enemy_id>, rest, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Strip newline character
        
        if (strncmp(command, "attack ", 7) == 0) {
            int enemy_id = atoi(&command[7]);
            attack_enemy(enemy_id);
        } else if (strcmp(command, "rest") == 0) {
            rest();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting game. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    if (player.health <= 0) {
        printf("Game Over! You have been defeated.\n");
    }

    return 0;
}