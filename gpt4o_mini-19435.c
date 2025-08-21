//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 30
#define MAX_INPUT_LENGTH 100
#define HACK_THRESHOLD 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int hackingSkill;
    int isHacked;
} User;

void initializeUsers(User *users, int count) {
    const char *names[MAX_USERS] = {
        "Neo", "Morpheus", "Trinity", "Agent Smith", "Cypher", 
        "Oracle", "Tank", "Dozer", "Niobe", "Link", 
        "Smithy", "Ghost", "Athena", "Apoc", "Mace",
        "Smith", "Zed", "Raze", "Blade", "Raven", 
        "Echo", "Shade", "Viper", "Pulse", "Fury", 
        "Hacker", "Grim", "Pixel", "Byte", "Glitch",
        "Nexus", "Error", "Daemon", "Cipher", "Vector", 
        "Kraken", "Specter", "Hunter", "Havoc", "Shredder",
        "ByteSize", "PixelPusher", "ByteBandit", "Quantum", "Nova",
        "Jett", "Phantom", "Astra", "Coda", "Flux"
    };

    for (int i = 0; i < count; i++) {
        strcpy(users[i].name, names[i % MAX_USERS]);
        users[i].hackingSkill = rand() % 100;
        users[i].isHacked = 0;
    }
}

void displayUsers(User *users, int count) {
    printf("==== User Database ====\n");
    for (int i = 0; i < count; i++) {
        printf("User: %s, Hacking Skill: %d, Hacked Status: %s\n", 
               users[i].name, users[i].hackingSkill, 
               users[i].isHacked ? "YES" : "NO");
    }
    printf("=======================\n");
}

void attackUser(User *users, int attackerIndex, int victimIndex) {
    printf("%s is initiating a hack on %s...\n", users[attackerIndex].name, users[victimIndex].name);
    if (users[attackerIndex].hackingSkill >= HACK_THRESHOLD) {
        users[victimIndex].isHacked = 1;
        printf("%s successfully hacked %s!\n", users[attackerIndex].name, users[victimIndex].name);
    } else {
        printf("%s failed to hack %s.\n", users[attackerIndex].name, users[victimIndex].name);
    }
}

void printMainMenu() {
    printf("==== Cyberpunk Hacking Simulator ====\n");
    printf("1. Display Users\n");
    printf("2. Hack Another User\n");
    printf("3. Exit\n");
    printf("Choose an option: ");
}

int main() {
    srand(time(0)); // Seed for random number generation
    User users[MAX_USERS];
    int userCount = 10; // Change this to control how many users you want
    initializeUsers(users, userCount);
    
    int running = 1;
    while (running) {
        printMainMenu();
        
        char input[MAX_INPUT_LENGTH];
        fgets(input, sizeof(input), stdin);
        int choice = atoi(input);
        
        switch (choice) {
            case 1:
                displayUsers(users, userCount);
                break;
            case 2: {
                int attackerIndex, victimIndex;
                printf("Choose attacker index (0-%d): ", userCount - 1);
                fgets(input, sizeof(input), stdin);
                attackerIndex = atoi(input);
                
                printf("Choose victim index (0-%d): ", userCount - 1);
                fgets(input, sizeof(input), stdin);
                victimIndex = atoi(input);
                
                if (attackerIndex >= 0 && attackerIndex < userCount && 
                    victimIndex >= 0 && victimIndex < userCount && 
                    attackerIndex != victimIndex) {
                    attackUser(users, attackerIndex, victimIndex);
                } else {
                    printf("Invalid user indices. Try again.\n");
                }
                break;
            }
            case 3:
                running = 0;
                break;
            default:
                printf("Invalid option. Please choose again.\n");
        }
        
        printf("\n");
    }
    
    printf("Shutting down the simulation. Stay in the shadows...\n");
    return 0;
}