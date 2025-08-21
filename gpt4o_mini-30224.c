//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void startGame();
void forest();
void battle();
void treasure();
int randomInt(int min, int max);
int health = 100;

int main() {
    srand(time(0)); // Seed the random number generator
    printf("Welcome to the Dragon Quest!\n");
    printf("Brave Adventurer, your journey awaits you.\n");
    startGame();
    return 0;
}

void startGame() {
    char choice;
    printf("You find yourself at the edge of a dark forest.\n");
    printf("You have two options:\n");
    printf("1. Enter the forest (press 'f')\n");
    printf("2. Rest and prepare (press 'r')\n");
    while (1) {
        choice = getchar();
        getchar(); // Consume newline character
        if (choice == 'f') {
            forest();
            break;
        } else if (choice == 'r') {
            printf("You take a moment to rest and gather your strength.\n");
            printf("Health restored! Current health: %d\n", health);
            continue;
        } else {
            printf("Invalid choice. Please press 'f' to enter the forest or 'r' to rest.\n");
        }
    }
}

void forest() {
    char choice;
    printf("You venture into the forest, where shadows loom.\n");
    printf("You have three choices:\n");
    printf("1. Explore deeper into the woods (press 'e')\n");
    printf("2. Search for treasure (press 't')\n");
    printf("3. Return back (press 'b')\n");
  
    while (1) {
        choice = getchar();
        getchar(); // Consume newline character
        if (choice == 'e') {
            battle();
            break;
        } else if (choice == 't') {
            treasure();
            break;
        } else if (choice == 'b') {
            printf("You decided to return safely to the edge of the forest.\n");
            startGame();
            break;
        } else {
            printf("Invalid choice. Please press 'e' to explore, 't' for treasure or 'b' to return.\n");
        }
    }
}

void battle() {
    printf("A wild dragon appears!\n");
    int dragonHealth = 50;
    char choice;

    while (dragonHealth > 0 && health > 0) {
        printf("Your health: %d | Dragon's health: %d\n", health, dragonHealth);
        printf("Choose your action:\n");
        printf("1. Attack (press 'a')\n");
        printf("2. Defend (press 'd')\n");

        choice = getchar();
        getchar(); // Consume newline character
        if (choice == 'a') {
            int damage = randomInt(10, 20);
            dragonHealth -= damage;
            printf("You dealt %d damage!\n", damage);
        } else if (choice == 'd') {
            int reducedDamage = randomInt(5, 15);
            health -= reducedDamage;
            printf("The dragon attacked! You took %d damage.\n", reducedDamage);
        } else {
            printf("Invalid choice. Please press 'a' to attack or 'd' to defend.\n");
            continue;
        }
    }

    if (health <= 0) {
        printf("You have been defeated. Game Over!\n");
        exit(0);
    } else {
        printf("Congratulations! You have defeated the dragon!\n");
        health += 20; // Heal after winning
        printf("Your health is restored to: %d\n", health);
        forest(); // Return to forest after victory
    }
}

void treasure() {
    printf("You search for treasure and find a hidden chest!\n");
    int loot = randomInt(10, 50);
    health += loot;
    printf("You have gained %d health from the treasure! Current health: %d\n", loot, health);
    forest(); // Returning to the forest after finding treasure
}

int randomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}