//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Character attributes
typedef struct {
    int health;  // Current health points
    int max_health;  // Maximum health points
    int attack;  // Attack strength
    int defense;  // Defense strength
} Attributes;

// Character struct
typedef struct {
    char *name;  // Character's name
    Attributes attributes;  // Character's attributes
    int level;  // Character's level
    int experience;  // Character's experience points
} Character;

// Enemy struct
typedef struct {
    char *name;  // Enemy's name
    Attributes attributes;  // Enemy's attributes
    int level;  // Enemy's level
} Enemy;

// Function to create a new character
Character *create_character(const char *name, int health, int attack, int defense) {
    Character *character = malloc(sizeof(Character));
    if (character == NULL) {
        return NULL;
    }

    character->name = strdup(name);
    character->attributes.health = health;
    character->attributes.max_health = health;
    character->attributes.attack = attack;
    character->attributes.defense = defense;
    character->level = 1;
    character->experience = 0;

    return character;
}

// Function to create a new enemy
Enemy *create_enemy(const char *name, int health, int attack, int defense) {
    Enemy *enemy = malloc(sizeof(Enemy));
    if (enemy == NULL) {
        return NULL;
    }

    enemy->name = strdup(name);
    enemy->attributes.health = health;
    enemy->attributes.max_health = health;
    enemy->attributes.attack = attack;
    enemy->attributes.defense = defense;
    enemy->level = 1;

    return enemy;
}

// Function to attack an enemy
int attack_enemy(Character *character, Enemy *enemy) {
    int damage = character->attributes.attack - enemy->attributes.defense;
    if (damage < 0) {
        damage = 0;
    }

    enemy->attributes.health -= damage;

    return damage;
}

// Function to check if an enemy is dead
int is_enemy_dead(Enemy *enemy) {
    return enemy->attributes.health <= 0;
}

// Function to gain experience points
int gain_experience(Character *character, int experience) {
    character->experience += experience;

    // Check if the character has leveled up
    while (character->experience >= 100 * character->level) {
        character->level++;
        character->attributes.health = character->attributes.max_health += 10;
        character->attributes.attack += 2;
        character->attributes.defense += 1;
    }

    return character->level;
}

// Function to print the character's stats
void print_stats(Character *character) {
    printf("Name: %s\n", character->name);
    printf("Level: %d\n", character->level);
    printf("Health: %d/%d\n", character->attributes.health, character->attributes.max_health);
    printf("Attack: %d\n", character->attributes.attack);
    printf("Defense: %d\n", character->attributes.defense);
}

// Main game loop
int main(void) {
    // Create the player character
    Character *player = create_character("Sir Reginald", 100, 10, 5);

    // Create an enemy
    Enemy *enemy = create_enemy("Goblin", 50, 5, 2);

    // Game loop
    while (1) {
        // Print the character's stats
        print_stats(player);

        // Print the enemy's stats
        printf("Enemy: %s\n", enemy->name);
        printf("Health: %d/%d\n", enemy->attributes.health, enemy->attributes.max_health);

        // Get the player's input
        char input;
        printf("Enter a command (a/d/h/q): ");
        scanf(" %c", &input);

        // Handle the player's input
        switch (input) {
            case 'a':  // Attack
                int damage = attack_enemy(player, enemy);
                printf("You attacked the %s for %d damage!\n", enemy->name, damage);
                if (is_enemy_dead(enemy)) {
                    printf("You killed the %s!\n", enemy->name);
                    gain_experience(player, 100);
                }
                break;
            case 'd':  // Defend
                printf("You defend yourself.\n");
                break;
            case 'h':  // Heal
                if (player->attributes.health < player->attributes.max_health) {
                    player->attributes.health += 10;
                    if (player->attributes.health > player->attributes.max_health) {
                        player->attributes.health = player->attributes.max_health;
                    }
                    printf("You healed yourself for 10 health.\n");
                } else {
                    printf("You are already at full health.\n");
                }
                break;
            case 'q':  // Quit
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid command.\n");
                break;
        }

        // Enemy's turn
        if (!is_enemy_dead(enemy)) {
            int damage = attack_enemy(enemy, player);
            printf("The %s attacked you for %d damage!\n", enemy->name, damage);
            if (player->attributes.health <= 0) {
                printf("You died!\n");
                return 0;
            }
        }
    }

    return 0;
}