//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_HACKERS 10

typedef struct {
    char name[30];
    unsigned int accessLevel;
    unsigned int skills; // Bitmask for skills (stealth, coding, hardware)
} Hacker;

Hacker hackers[MAX_HACKERS];

void initHackers() {
    for (int i = 0; i < MAX_HACKERS; i++) {
        snprintf(hackers[i].name, sizeof(hackers[i].name), "Hacker_%d", i + 1);
        hackers[i].accessLevel = rand() % 16; // Random access levels from 0 to 15
        hackers[i].skills = rand() % 8; // Skills are represented by 3 bits (0-7)
    }
}

void displayHackers() {
    printf("\n--- List of Hackers ---\n");
    for (int i = 0; i < MAX_HACKERS; i++) {
        printf("Name: %s | Access Level: %u | Skills: ", hackers[i].name, hackers[i].accessLevel);
        printf("%u (Bitmask: %03b)\n", hackers[i].skills, hackers[i].skills);
    }
}

void hackSystem(Hacker *hacker, unsigned int targetAccess) {
    printf("\n%s is attempting to hack the system...\n", hacker->name);
    printf("Target access level: %u\n", targetAccess);
    
    // Use bitwise AND to determine if the hacker can access the target
    if ((hacker->accessLevel & targetAccess) == targetAccess) {
        printf("Access Granted!\n");
        unsigned int successSkills = hacker->skills & (0b000101); // Fighting & Coding
        printf("%s skill outcomes: ", hacker->name);
        if (successSkills) {
            if (successSkills & 0b000001) printf("Fighting success! ");
            if (successSkills & 0b000100) printf("Coding success!");
            printf("\n");
        } else {
            printf("No skills were successful.\n");
        }
    } else {
        printf("Access Denied! Security protocols engaged.\n");
    }
}

void enhanceSkills(Hacker *hacker) {
    printf("\nEnhancing skills for %s...\n", hacker->name);
    unsigned int newSkills = hacker->skills | (0b000111); // Adds new skills
    hacker->skills = newSkills;
    printf("Skills enhanced to: %u (Bitmask: %03b)\n", hacker->skills, hacker->skills);
}

int main() {
    srand(time(0));
    initHackers();
    displayHackers();

    // Simulate hacking attempts
    for (int i = 0; i < MAX_HACKERS; i++) {
        unsigned int targetAccess = 0b0101; // Set the target access level
        hackSystem(&hackers[i], targetAccess);
        if (hackers[i].accessLevel < targetAccess) {
            enhanceSkills(&hackers[i]);
        }
    }

    return 0;
}