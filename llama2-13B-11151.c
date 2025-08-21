//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DRAGON_NAME "Sir Cedric of Tidworth"
#define DRAGON_HEALTH 100
#define DRAGON_ATTACK 50
#define KNIGHT_NAME "Sir Lancelot of Camelot"
#define KNIGHT_HEALTH 100
#define KNIGHT_ATTACK 20

// Structure to hold knight and dragon information
typedef struct {
    char *name;
    int health;
    int attack;
} knight_dragon_t;

// Function to initialize knight and dragon information
void init_knight_dragon(knight_dragon_t *kd) {
    kd->name = DRAGON_NAME;
    kd->health = DRAGON_HEALTH;
    kd->attack = DRAGON_ATTACK;
}

// Function to print knight and dragon information
void print_knight_dragon(knight_dragon_t kd) {
    printf("Knight: %s (%d health, %d attack)\n", kd.name, kd.health, kd.attack);
}

// Function to reduce knight health by dragon attack
void take_damage(knight_dragon_t *kd, int amount) {
    kd->health -= amount;
    if (kd->health < 0) {
        kd->health = 0;
    }
}

// Function to determine if knight has won or lost
int is_knight_won(knight_dragon_t kd) {
    if (kd.health > 0) {
        return 1; // Knight has won
    } else {
        return 0; // Knight has lost
    }
}

// Function to determine if dragon has won or lost
int is_dragon_won(knight_dragon_t kd) {
    if (kd.health <= 0) {
        return 1; // Dragon has won
    } else {
        return 0; // Dragon has lost
    }
}

int main() {
    knight_dragon_t knight, dragon;
    init_knight_dragon(&knight);
    init_knight_dragon(&dragon);

    // Battle begins
    while (1) {
        // Knight attacks dragon
        take_damage(&dragon, knight.attack);

        // Check if dragon has won or lost
        if (is_dragon_won(dragon)) {
            break;
        }

        // Dragon attacks knight
        take_damage(&knight, dragon.attack);

        // Check if knight has won or lost
        if (is_knight_won(knight)) {
            break;
        }
    }

    // Print final health of knight and dragon
    print_knight_dragon(knight);
    print_knight_dragon(dragon);

    return 0;
}