//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256
#define MAX_FACTORS 5

// Struct to hold conspiracy theory data
typedef struct {
    char topic[MAX_LENGTH];
    char factors[MAX_FACTORS][MAX_LENGTH];
    char conclusion[MAX_LENGTH];
} ConspiracyTheory;

// Function to generate a random conspiracy theory
ConspiracyTheory generate_conspiracy_theory() {
    ConspiracyTheory theory;

    // Sample topics
    char *topics[] = {
        "the moon landing",
        "Area 51",
        "the COVID-19 vaccine",
        "Bigfoot sightings",
        "the flat Earth theory",
        "the Illuminati",
        "aliens among us",
        "the Bermuda Triangle",
        "mind control by governments",
        "the secret life of cats"
    };

    // Sample factors
    char *factors[] = {
        "government manipulation",
        "ancient artifacts",
        "hidden technology",
        "mainstream media censorship",
        "secret societies",
        "alien technologies",
        "corporate greed",
        "psychological experiments",
        "time travel",
        "dimensional rifts"
    };

    // Sample conclusions
    char *conclusions[] = {
        "is a distraction from reality.",
        "proves that we are not alone in the universe.",
        "is a cover-up for a larger secret.",
        "reveals the truth about human evolution.",
        "shows how deep the rabbit hole goes.",
        "indicates a larger cosmic plan at play.",
        "is part of a psychological operation.",
        "leads to the realization that nothing is as it seems.",
        "serves as a warning from the past.",
        "suggests that we are living in a simulation."
    };

    // Randomly select a topic
    srand(time(NULL));
    int topic_index = rand() % (sizeof(topics) / sizeof(topics[0]));
    strcpy(theory.topic, topics[topic_index]);

    // Randomly select factors
    int num_factors = rand() % MAX_FACTORS + 1; // At least one factor
    for (int i = 0; i < num_factors; i++) {
        int factor_index = rand() % (sizeof(factors) / sizeof(factors[0]));
        strcpy(theory.factors[i], factors[factor_index]);
    }

    // Randomly select a conclusion
    int conclusion_index = rand() % (sizeof(conclusions) / sizeof(conclusions[0]));
    strcpy(theory.conclusion, conclusions[conclusion_index]);

    return theory;
}

// Function to display a conspiracy theory
void display_theory(ConspiracyTheory theory) {
    printf("Topic: %s\n", theory.topic);
    printf("Factors Involved:\n");
    for (int i = 0; i < MAX_FACTORS && strlen(theory.factors[i]) > 0; i++) {
        printf("- %s\n", theory.factors[i]);
    }
    printf("Conclusion: %s\n\n", theory.conclusion);
}

int main() {
    // Print a title
    printf("Random Conspiracy Theory Generator\n");
    printf("-----------------------------------\n\n");

    // Generate and display multiple conspiracy theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        ConspiracyTheory theory = generate_conspiracy_theory();
        display_theory(theory);
    }

    return 0;
}