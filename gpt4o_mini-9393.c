//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int sides;
    char* description;
} Die;

void initializeDie(Die* die, int sides, const char* description) {
    die->sides = sides;
    die->description = (char*)description;
}

int rollDie(Die* die) {
    return (rand() % die->sides) + 1;
}

void displayRoll(int roll, const Die* die) {
    printf("The roll for the %s is: %d\n", die->description, roll);
}

void sherlockHolmesStyle(int rolls, Die* die) {
    printf("In the esteemed style of Sir Arthur Conan Doyle's detective, Sherlock Holmes:\n\n");
    printf("While pondering various mysteries of the world, I chance upon a curious die with %d sides.\n", die->sides);

    for (int i = 0; i < rolls; i++) {
        int result = rollDie(die);
        displayRoll(result, die);
        
        if (i % 5 == 0 && i != 0) {
            printf("As I rolled yet again, the numbers seem to weave a tapestry of fate...\n\n");
        }
    }

    printf("The case of the rolled die has reached a conclusion, my dear Watson.\n\n");
    printf("Until we meet the next enigma!\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Die d6;
    
    initializeDie(&d6, 6, "standard six-sided die");
    
    int totalRolls = 20; // Arbitrary number of rolls
    sherlockHolmesStyle(totalRolls, &d6);
    
    return 0;
}