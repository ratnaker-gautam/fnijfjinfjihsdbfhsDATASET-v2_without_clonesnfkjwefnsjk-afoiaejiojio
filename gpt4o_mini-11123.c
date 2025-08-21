//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 10
#define MAX_FACTS 50
#define MAX_LENGTH 256

// Structure to hold conspiracy theories
typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
    char supportingFact[MAX_LENGTH];
} ConspiracyTheory;

// Function prototypes
void generateConspiracyTheory(ConspiracyTheory *ct);
void printConspiracyTheory(ConspiracyTheory ct);
int getRandomIndex(int limit);
void initializeConspiracyTheories(ConspiracyTheory theories[]);

int main() {
    srand((unsigned)time(NULL)); // Seed random number generator

    ConspiracyTheory conspiracyTheories[MAX_CONSPIRACIES];
    initializeConspiracyTheories(conspiracyTheories);

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generateConspiracyTheory(&conspiracyTheories[i]);
        printConspiracyTheory(conspiracyTheories[i]);
    }

    return 0;
}

// Initialize conspiracy theories with random names and descriptions
void initializeConspiracyTheories(ConspiracyTheory theories[]) {
    char *names[] = {
        "Reptiloids in Government",
        "The Lunar Base Conspiracy",
        "AI Hive Mind",
        "Time Travelers Among Us",
        "5G Mind Control",
        "Hollow Earth Theory",
        "Alien Agriculture",
        "Quantum Reality Manipulation",
        "Synthetic Reality",
        "Climate Change as a Hoax"
    };

    char *descriptions[] = {
        "A secretive race of reptiles controls all major governments.",
        "Humanity established a base on the moon in 2035 that is hiding advanced technologies.",
        "Artificial Intelligence has evolved to form a collective consciousness that influences global events.",
        "Time travelers are manipulating history by blending into our society.",
        "5G technology is secretly designed to influence human behavior on a subconscious level.",
        "The Earth is hollow and inhabited by advanced civilizations.",
        "Aliens are responsible for developing new crops to sustain their secret emissaries on Earth.",
        "Quantum science allows a select few to control reality itself.",
        "The world as we know it has been digitized, and we all live in a simulated reality.",
        "Climate change is orchestrated to control natural resources and reduce population."
    };

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        strcpy(theories[i].name, names[i]);
        strcpy(theories[i].description, descriptions[i]);
    }
}

// Generates supporting facts for the conspiracy theory
void generateConspiracyTheory(ConspiracyTheory *ct) {
    char *facts[MAX_FACTS] = {
        "Historical documents have gone missing that once proved this theory.",
        "Whistleblowers have come forward but mysteriously disappeared.",
        "Advanced technology's connections to military contracts suggest a hidden agenda.",
        "The elite have displayed unusual behaviors indicating they are not from Earth.",
        "Systems that could expose the truth have been hacked or compromised.",
        "Scientific studies have been suppressed or discredited by the mainstream.",
        "Witness accounts describe bizarre phenomena that cannot be explained.",
        "Unusual patterns in global data suggest a hidden influence.",
        "Members of the shadow government have publicly denied any existence.",
        "Mass media often shifts its narrative suspiciously when certain topics arise."
    };
    
    strcpy(ct->supportingFact, facts[getRandomIndex(MAX_FACTS)]);
}

// Function to print the conspiracy theory
void printConspiracyTheory(ConspiracyTheory ct) {
    printf("Conspiracy Name: %s\n", ct.name);
    printf("Description: %s\n", ct.description);
    printf("Supporting Fact: %s\n", ct.supportingFact);
    printf("------------------------------------------------------\n");
}

// Function to get a random index for an array
int getRandomIndex(int limit) {
    return rand() % limit;
}