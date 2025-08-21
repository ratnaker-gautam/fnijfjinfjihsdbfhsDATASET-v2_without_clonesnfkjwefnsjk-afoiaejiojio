//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CREATURES 100
#define MAGIC_PAYLOAD 10

typedef enum {
    GOBLIN,
    DRAGON,
    ELF,
    UNICORN,
    NUMBER_OF_CREATURES
} CreatureType;

typedef struct {
    CreatureType type;
    char name[30];
    int health;
    int magic;
} Creature;

const char *creatureNames[NUMBER_OF_CREATURES] = {
    "Gobbler",
    "Firebreath",
    "Lightfoot",
    "Starshine"
};

// Function to create a creature
void create_creature(Creature *creature, CreatureType type) {
    creature->type = type;
    strcpy(creature->name, creatureNames[type]);
    creature->health = rand() % 100 + 1; // Health in range [1, 100]
    creature->magic = rand() % 50 + 1; // Magic in range [1, 50]
}

// Function to simulate an attack
void attack(Creature *attacker, Creature *defender) {
    if (attacker->magic >= MAGIC_PAYLOAD) {
        printf("%s attacks %s!\n", attacker->name, defender->name);
        defender->health -= (rand() % 20 + 1); // Damage in range [1, 20]
        attacker->magic -= MAGIC_PAYLOAD;
        printf("%s's health: %d\n", defender->name, defender->health);
        printf("%s's magic: %d\n", attacker->name, attacker->magic);
    } else {
        printf("%s does not have enough magic to attack!\n", attacker->name);
    }
}

// Function to heal a creature
void heal(Creature *creature) {
    printf("%s casts a healing spell!\n", creature->name);
    creature->health += (rand() % 15 + 1); // Heal in range [1, 15]
    printf("%s's new health: %d\n", creature->name, creature->health);
}

// Main game loop
void game_loop() {
    Creature creatures[MAX_CREATURES];
    int creature_count = 0;
    
    // Seed random number generator
    srand(time(NULL));

    // Create some creatures
    for (int i = 0; i < 10; i++) {
        create_creature(&creatures[creature_count++], rand() % NUMBER_OF_CREATURES);
    }

    // Example interactions
    for (int i = 0; i < creature_count - 1; i++) {
        attack(&creatures[i], &creatures[i + 1]);
        if (creatures[i + 1].health > 0) {
            heal(&creatures[i + 1]);
        }
    }
}

int main(void) {
    printf("Welcome to the Mystical Kingdom!\n");
    game_loop();
    printf("The game has ended.\n");
    return 0;
}