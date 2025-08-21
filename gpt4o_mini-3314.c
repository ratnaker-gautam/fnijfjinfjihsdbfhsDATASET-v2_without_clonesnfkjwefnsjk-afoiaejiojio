//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The Kingdom of C
#define MAX_KNIGHTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int strength;
} Knight;

void initializeKnight(Knight *knight, const char *name, int health, int strength) {
    strncpy(knight->name, name, MAX_NAME_LENGTH);
    knight->health = health;
    knight->strength = strength;
}

void displayKnight(const Knight knight) {
    printf("Knight's Name: %s\n", knight.name);
    printf("Health: %d\n", knight.health);
    printf("Strength: %d\n", knight.strength);
}

void joust(Knight *challenger, Knight *opponent) {
    printf("%s challenges %s to a joust!\n", challenger->name, opponent->name);
    
    // The combat mechanics
    if (challenger->strength > opponent->strength) {
        opponent->health -= 20; // Opponent takes damage
        printf("%s hits %s! %s's health is now %d.\n", 
               challenger->name, opponent->name, opponent->name, opponent->health);
    } else {
        challenger->health -= 20; // Challenger takes damage
        printf("%s hits %s! %s's health is now %d.\n", 
               opponent->name, challenger->name, challenger->name, challenger->health);
    }
}

void displayHealthStatus(Knight knights[], int count) {
    printf("\nHealth Status of Knights:\n");
    for (int i = 0; i < count; i++) {
        displayKnight(knights[i]);
    }
}

int main() {
    printf("Welcome to the Kingdom of C!\n");
    printf("A land ruled by brave knights and fierce jousts!\n\n");

    Knight knights[MAX_KNIGHTS];
    int knightCount = 0;

    // Initialize some knights
    initializeKnight(&knights[knightCount++], "Sir Lancelot", 100, 25);
    initializeKnight(&knights[knightCount++], "Dame Guinevere", 100, 20);
    initializeKnight(&knights[knightCount++], "Sir Galahad", 100, 22);
    initializeKnight(&knights[knightCount++], "Sir Percival", 100, 18);

    // Display all knights
    displayHealthStatus(knights, knightCount);

    // Commence the joust
    joust(&knights[0], &knights[1]); // Lancelot vs Guinevere
    joust(&knights[2], &knights[3]); // Galahad vs Percival

    // Final health status after jousts
    displayHealthStatus(knights, knightCount);

    // Declare the winner based on health
    printf("\nFinal Battle Results:\n");
    for (int i = 0; i < knightCount; i++) {
        if (knights[i].health > 0) {
            printf("%s survives the jousts with remaining health of %d!\n", 
                   knights[i].name, knights[i].health);
        } else {
            printf("%s has fallen in battle...\n", knights[i].name);
        }
    }

    printf("\nMay the bravest knight rule the Kingdom of C!\n");
    return 0;
}