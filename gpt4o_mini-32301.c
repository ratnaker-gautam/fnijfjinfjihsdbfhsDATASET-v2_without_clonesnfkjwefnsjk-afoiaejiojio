//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SURVIVORS 100
#define MAX_WEAPONS 50
#define MAX_LENGTH 256

typedef struct {
    char name[MAX_LENGTH];
    int age;
    int health;
    int energy;
} Survivor;

typedef struct {
    char type[MAX_LENGTH];
    int damage;
    int durability;
} Weapon;

Survivor survivors[MAX_SURVIVORS];
Weapon weapons[MAX_WEAPONS];
int survivorCount = 0;
int weaponCount = 0;

// Function to add a survivor
void addSurvivor(char *name, int age) {
    if (survivorCount < MAX_SURVIVORS) {
        strcpy(survivors[survivorCount].name, name);
        survivors[survivorCount].age = age;
        survivors[survivorCount].health = 100; // Starting health
        survivors[survivorCount].energy = 100; // Starting energy
        survivorCount++;
        printf("Survivor %s added to the group.\n", name);
    } else {
        printf("Cannot add more survivors, maximum reached!\n");
    }
}

// Function to add a weapon
void addWeapon(char *type, int damage, int durability) {
    if (weaponCount < MAX_WEAPONS) {
        strcpy(weapons[weaponCount].type, type);
        weapons[weaponCount].damage = damage;
        weapons[weaponCount].durability = durability;
        weaponCount++;
        printf("Weapon %s added to the inventory.\n", type);
    } else {
        printf("Cannot add more weapons, inventory full!\n");
    }
}

// Function to simulate a scavenging mission
void scavengingMission() {
    srand(time(0));
    printf("Scavenging mission initiated!\n");
    for (int i = 0; i < survivorCount; i++) {
        int staminaCost = rand() % 20 + 10; // Random cost between 10 & 30
        if (survivors[i].energy >= staminaCost) {
            survivors[i].energy -= staminaCost;
            printf("%s scavenged successfully, remaining energy: %d\n", survivors[i].name, survivors[i].energy);
            // Randomly find a weapon
            if (rand() % 2) {
                int weaponIndex = rand() % weaponCount;
                printf("%s found a weapon: %s!\n", survivors[i].name, weapons[weaponIndex].type);
            } else {
                printf("%s found nothing during scavenging.\n", survivors[i].name);
            }
        } else {
            printf("%s is too exhausted to scavenge.\n", survivors[i].name);
        }
    }
}

// Function to display status of survivors
void displayStatus() {
    printf("\n--- Survivor Status ---\n");
    for (int i = 0; i < survivorCount; i++) {
        printf("Name: %s, Age: %d, Health: %d, Energy: %d\n", 
               survivors[i].name, survivors[i].age, survivors[i].health, survivors[i].energy);
    }
    printf("\n--- End of Status ---\n");
}

int main() {
    printf("Welcome to Survivor's Data Management System in the Post-Apocalyptic World!\n");

    // Adding some survivors
    addSurvivor("Alice", 30);
    addSurvivor("Bob", 25);
    addSurvivor("Charlie", 22);

    // Adding some weapons
    addWeapon("Baseball Bat", 10, 50);
    addWeapon("Crossbow", 15, 30);
    addWeapon("Rusty Knife", 5, 20);

    // Display initial status
    displayStatus();

    // Perform some scavenging missions
    scavengingMission();
    scavengingMission();

    // Display final survivor status
    displayStatus();

    return 0;
}