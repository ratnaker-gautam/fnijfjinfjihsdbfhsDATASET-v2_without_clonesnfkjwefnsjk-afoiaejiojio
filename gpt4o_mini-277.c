//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define structures
typedef struct {
    char name[30];
    int magicPower;
    int wisdom;
    int bravery;
} Knight;

typedef struct {
    char name[30];
    int cunning;
    int strength;
    int numbers;
} Alien;

// Function Declarations
void initializeKnight(Knight *k, char *name, int magicPower, int wisdom, int bravery);
void initializeAlien(Alien *a, char *name, int cunning, int strength, int numbers);
double calculateProbability(Knight k, Alien a);
void displayResults(Knight k, Alien a, double probability);

// Main Function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create Knights
    Knight nobleKnight;
    initializeKnight(&nobleKnight, "Sir Lancelot", rand() % 50 + 50, rand() % 30 + 70, rand() % 40 + 60);

    // Create Aliens
    Alien fearsomeAlien;
    initializeAlien(&fearsomeAlien, "Zorg the Terrible", rand() % 60 + 40, rand() % 50 + 50, rand() % 100 + 100);

    // Calculate the probability
    double probability = calculateProbability(nobleKnight, fearsomeAlien);

    // Display the results
    displayResults(nobleKnight, fearsomeAlien, probability);

    return 0;
}

// Function Definitions
void initializeKnight(Knight *k, char *name, int magicPower, int wisdom, int bravery) {
    snprintf(k->name, sizeof(k->name), "%s", name);
    k->magicPower = magicPower;
    k->wisdom = wisdom;
    k->bravery = bravery;
}

void initializeAlien(Alien *a, char *name, int cunning, int strength, int numbers) {
    snprintf(a->name, sizeof(a->name), "%s", name);
    a->cunning = cunning;
    a->strength = strength;
    a->numbers = numbers;
}

double calculateProbability(Knight k, Alien a) {
    double knightStrength = (k.magicPower + k.wisdom + k.bravery) / 3.0;
    double alienStrength = (a.cunning + a.strength + a.numbers) / 3.0;

    double baseProbability = (knightStrength / (knightStrength + alienStrength)) * 100;
    // A chance event to modify the result slightly
    double eventModifier = (rand() % 21 - 10); // Range from -10 to +10
    double finalProbability = baseProbability + eventModifier;

    if(finalProbability < 0) finalProbability = 0;
    if(finalProbability > 100) finalProbability = 100;
    
    return finalProbability;
}

void displayResults(Knight k, Alien a, double probability) {
    printf("=== Kingdom of C ===\n");
    printf("Noble Knight: %s\n", k.name);
    printf("  Magic Power: %d\n", k.magicPower);
    printf("  Wisdom: %d\n", k.wisdom);
    printf("  Bravery: %d\n", k.bravery);
    
    printf("Fearsome Alien: %s\n", a.name);
    printf("  Cunning: %d\n", a.cunning);
    printf("  Strength: %d\n", a.strength);
    printf("  Numbers: %d\n", a.numbers);
    
    printf("Probability of Knight's Victory: %.2f%%\n", probability);
    
    if(probability > 50) {
        printf("The Knight shall triumph!\n");
    } else {
        printf("Alas! The Knight's chances are grim!\n");
    }
    
    printf("May the winds of fortune favor the brave!\n");
}