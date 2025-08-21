//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100 // Maximum length for the conspiracy theory strings
#define NUM_THEORIES 5 // Total theories
#define NUM_FACTS 10   // Total facts to combine

// Structure to hold a conspiracy theory
typedef struct {
    char theory[MAX_LENGTH];
} Theory;

// Structure to hold a bizarre fact
typedef struct {
    char fact[MAX_LENGTH];
} Fact;

// Function prototypes
void generate_conspiracy_theory(Theory theories[], Fact facts[], int theory_count);
void initialize_theories(Theory theories[]);
void initialize_facts(Fact facts[]);
void randomize_order(int *arr, int size);

int main() {
    srand(time(NULL)); // Seed the random number generator

    Theory theories[NUM_THEORIES];
    Fact facts[NUM_FACTS];

    // Initialize the theories and facts
    initialize_theories(theories);
    initialize_facts(facts);

    // Generate a random conspiracy theory
    generate_conspiracy_theory(theories, facts, NUM_THEORIES);

    return 0;
}

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(Theory theories[], Fact facts[], int theory_count) {
    int rand_index = rand() % theory_count; // Random index for theories
    int rand_fact_index[3]; // To hold 3 random fact indices

    // Randomly select 3 facts
    for (int i = 0; i < 3; i++) {
        rand_fact_index[i] = rand() % NUM_FACTS;
    }

    printf("Conspiracy Theory:\n");
    printf("%s\n\n", theories[rand_index].theory);
    
    printf("Supporting Facts:\n");
    for (int i = 0; i < 3; i++) {
        printf("- %s\n", facts[rand_fact_index[i]].fact);
    }
}

// Function to initialize the conspiracy theories
void initialize_theories(Theory theories[]) {
    strcpy(theories[0].theory, "Aliens have infiltrated the government.");
    strcpy(theories[1].theory, "The moon landing was staged to distract from a global catastrophe.");
    strcpy(theories[2].theory, "Time travelers are influencing historical events to ensure their existence.");
    strcpy(theories[3].theory, "The world's oceans are secretly controlled by underwater UFOs.");
    strcpy(theories[4].theory, "Sharks are bio-engineered drones used for espionage.");
}

// Function to initialize the bizarre facts
void initialize_facts(Fact facts[]) {
    strcpy(facts[0].fact, "Over 30% of global peanut production is controlled by one corporation.");
    strcpy(facts[1].fact, "Pineapples take about two years to grow, yet they're on every pizza.");
    strcpy(facts[2].fact, "Election votes can be hacked without anyone noticing.");
    strcpy(facts[3].fact, "Cats can see into alternate dimensions but pretend not to.");
    strcpy(facts[4].fact, "There are secret societies that communicate using coded messages in everyday products.");
    strcpy(facts[5].fact, "Toothpaste is a covert tool used to monitor human behavior.");
    strcpy(facts[6].fact, "The number of secret government bases is equivalent to the number of states.");
    strcpy(facts[7].fact, "Mice can understand human speech but choose to ignore it.");
    strcpy(facts[8].fact, "Many artworks are created using mind control techniques to influence buyers.");
    strcpy(facts[9].fact, "Every major illness can be traced back to industrial waste disguised as medicine.");
}

// Function to randomize the order of facts (not used, but an extra feature)
void randomize_order(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int j = i + rand() / (RAND_MAX / (size - i) + 1);
        int temp = arr[j];
        arr[j] = arr[i];
        arr[i] = temp;
    }
}