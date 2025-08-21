//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the structure for conspiracy theories
typedef struct {
    char* mainTheory;
    char* conspirators[5];
    char* locations[5];
    char* artifacts[5];
} ConspiracyTheory;

// Function declarations
void generateRandomTheory(ConspiracyTheory* theory);
void printTheory(ConspiracyTheory theory);
char* getRandomElement(char* array[], int size);

int main() {
    // Seed the random number generator
    srand(time(0));

    // Allocate memory for a conspiracy theory
    ConspiracyTheory theory;
    theory.mainTheory = "The government has secretly developed a technology that controls the weather.";
    theory.conspirators[0] = "Illuminati";
    theory.conspirators[1] = "NASA";
    theory.conspirators[2] = "Private military contractors";
    theory.conspirators[3] = "Big Pharma";
    theory.conspirators[4] = "Local governments";
    
    theory.locations[0] = "Area 51";
    theory.locations[1] = "The Bermuda Triangle";
    theory.locations[2] = "The Moon";
    theory.locations[3] = "The Vatican Archives";
    theory.locations[4] = "Deep Underground Military Bases";

    theory.artifacts[0] = "The Ark of the Covenant";
    theory.artifacts[1] = "A stolen piece of the original Stonehenge";
    theory.artifacts[2] = "A secret alien communication device";
    theory.artifacts[3] = "A vial of the first vaccine ever created";
    theory.artifacts[4] = "A hidden manuscript from Atlantis";

    // Generate a random conspiracy theory
    generateRandomTheory(&theory);

    // Print the generated conspiracy theory
    printTheory(theory);

    return 0;
}

void generateRandomTheory(ConspiracyTheory* theory) {
    // Randomize the main theory
    theory->mainTheory = "The moon landing was staged to distract us from the real battle against extraterrestrial beings.";
    
    // Systematically shuffle the conspirators, locations, and artifacts
    for (int i = 0; i < 5; i++) {
        int randomIndex = rand() % 5;
        char* temp = theory->conspirators[i];
        theory->conspirators[i] = theory->conspirators[randomIndex];
        theory->conspirators[randomIndex] = temp;
        
        temp = theory->locations[i];
        theory->locations[i] = theory->locations[randomIndex];
        theory->locations[randomIndex] = temp;
        
        temp = theory->artifacts[i];
        theory->artifacts[i] = theory->artifacts[randomIndex];
        theory->artifacts[randomIndex] = temp;
    }
}

void printTheory(ConspiracyTheory theory) {
    // Print out the conspiracy theory
    printf("Conspiracy Theory:\n");
    printf("%s\n\n", theory.mainTheory);
    printf("Potential Conspirators:\n");
    for (int i = 0; i < 5; i++) {
        printf("- %s\n", theory.conspirators[i]);
    }
    printf("\nSuspicious Locations:\n");
    for (int i = 0; i < 5; i++) {
        printf("- %s\n", theory.locations[i]);
    }
    printf("\nNotable Artifacts:\n");
    for (int i = 0; i < 5; i++) {
        printf("- %s\n", theory.artifacts[i]);
    }
    printf("\n\nThis must be shared before the truth is erased!\n");
}