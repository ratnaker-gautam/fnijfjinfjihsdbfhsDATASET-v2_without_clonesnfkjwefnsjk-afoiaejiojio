//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_USERS 50
#define MAX_NAME_LEN 30
#define MAX_CYBERWARE 5

typedef struct {
    char name[MAX_NAME_LEN];
    int userID;
    float health;
    float powerLevel;
    float skills[MAX_CYBERWARE];
} User;

void initializeUser(User *user, int id) {
    snprintf(user->name, MAX_NAME_LEN, "Runner_%03d", id);
    user->userID = id;
    user->health = 100.0;
    user->powerLevel = 0.0;
    
    // Initialize cyber skills randomly
    for (int i = 0; i < MAX_CYBERWARE; i++) {
        user->skills[i] = (float)(rand() % 101); // Random skill level between 0 and 100
    }
}

void displayUser(User *user) {
    printf("UserID: %d\n", user->userID);
    printf("Name: %s\n", user->name);
    printf("Health: %.2f\n", user->health);
    printf("Power Level: %.2f\n", user->powerLevel);
    
    printf("Cyber Skills:\n");
    for (int i = 0; i < MAX_CYBERWARE; i++) {
        printf(" - Skill [%d]: %.2f\n", i + 1, user->skills[i]);
    }
    printf("\n");
}

float calculateTotalPowerLevel(User *user) {
    float totalPower = 0.0;
    for (int i = 0; i < MAX_CYBERWARE; i++) {
        totalPower += user->skills[i];
    }
    user->powerLevel = totalPower / MAX_CYBERWARE; // Average power level
    return user->powerLevel;
}

void simulateBattle(User *attacker, User *defender) {
    printf("Battle Initiated: %s (Power: %.2f) vs %s (Power: %.2f)\n", 
           attacker->name, attacker->powerLevel, defender->name, defender->powerLevel);
    
    float damage = (attacker->powerLevel * 0.2) - (defender->powerLevel * 0.1);
    if (damage < 0) damage = 0; // No negative damage
    
    // Inflict damage
    defender->health -= damage;
    
    if (defender->health < 0) defender->health = 0;
    
    printf("%s inflicted %.2f damage. %s's remaining health: %.2f\n\n",
           attacker->name, damage, defender->name, defender->health);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    User users[MAX_USERS];
    
    // Initialize users
    for (int i = 0; i < MAX_USERS; i++) {
        initializeUser(&users[i], i + 1);
        calculateTotalPowerLevel(&users[i]);
    }

    // Display users
    for (int i = 0; i < MAX_USERS; i++) {
        displayUser(&users[i]);
    }

    // Simulate a few random battles
    for (int i = 0; i < 5; i++) {
        int attackerIndex = rand() % MAX_USERS;
        int defenderIndex;
        do {
            defenderIndex = rand() % MAX_USERS;
        } while (defenderIndex == attackerIndex); // Ensure different users
        
        simulateBattle(&users[attackerIndex], &users[defenderIndex]);
    }
    
    // Final display of users
    printf("Final Status of Users:\n");
    for (int i = 0; i < MAX_USERS; i++) {
        displayUser(&users[i]);
    }

    return 0;
}