//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_FACTORS 5
#define BUFFER_SIZE 256

// Structure to hold various components of a conspiracy theory
typedef struct {
    char *components[MAX_FACTORS];
    char *evidence[MAX_FACTORS];
    char *conclusions[MAX_FACTORS];
} ConspiracyTheory;

const char *main_components[MAX_THEORIES] = {
    "aliens",
    "government",
    "illuminati",
    "big pharma",
    "secret societies",
    "time travelers",
    "reptilians",
    "psychic powers",
    "cryptids",
    "corporate greed"
};

const char *supporting_evidence[MAX_THEORIES] = {
    "unexplainable phenomena",
    "classified documents",
    "fake news",
    "ancient texts",
    "leaked video footage",
    "personal testimonies",
    "conspiracy websites",
    "social media trends",
    "historical coincidences",
    "scientific studies"
};

const char *conclusion_statements[MAX_THEORIES] = {
    "is manipulating the masses.",
    "is hiding the truth.",
    "controls our reality.",
    "wants to keep us in the dark.",
    "is planning an invasion.",
    "has infiltrated our government.",
    "is using technology to control our minds.",
    "is creating a new world order.",
    "wants to eliminate dissent.",
    "is responsible for climate change."
};

// Function to randomly select a theory component
char* random_select(const char* selections[], size_t size) {
    return (char*)selections[rand() % size];
}

// Function to generate a random conspiracy theory
ConspiracyTheory generate_conspiracy_theory() {
    ConspiracyTheory theory;
    int used_indexes[MAX_FACTORS] = {0};
    int count = 0;

    // Randomly choose unique components for the theory
    while (count < MAX_FACTORS) {
        int index = rand() % MAX_THEORIES;
        int found = 0;

        // Check for uniqueness
        for (int i = 0; i < count; i++) {
            if (used_indexes[i] == index) {
                found = 1;
                break;
            }
        }
        
        if (!found) {
            theory.components[count] = (char*)main_components[index];
            theory.evidence[count] = (char*)supporting_evidence[index];
            theory.conclusions[count] = (char*)conclusion_statements[index];
            used_indexes[count] = index;
            count++;
        }
    }

    return theory;
}

// Function to display the generated conspiracy theory
void display_conspiracy_theory(ConspiracyTheory theory) {
    printf("Generated Conspiracy Theory:\n");
    for (int i = 0; i < MAX_FACTORS; i++) {
        printf("Factor %d: %s (%s) - Conclusion: %s\n", 
            i+1, theory.components[i], theory.evidence[i], theory.conclusions[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Generate and display a conspiracy theory
    ConspiracyTheory myTheory = generate_conspiracy_theory();
    display_conspiracy_theory(myTheory);

    return 0;
}