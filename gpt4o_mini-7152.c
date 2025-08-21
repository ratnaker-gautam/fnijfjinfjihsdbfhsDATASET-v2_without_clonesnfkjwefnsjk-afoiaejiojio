//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_FACTORS 5
#define MAX_BUFFER 256

// Structure to hold a conspiracy theory
typedef struct {
    char theory[MAX_BUFFER];
    char factors[MAX_FACTORS][MAX_BUFFER];
} ConspiracyTheory;

// Array of potential conspiracy theories
const char *basic_theories[MAX_THEORIES] = {
    "The moon landing was staged",
    "Aliens are living among us",
    "Lizard people control the government",
    "The earth is flat",
    "Bigfoot is actually an alien",
    "The COVID-19 vaccine is a microchip",
    "The Titanic was sunk on purpose",
    "Chemtrails are mind control agents",
    "The credits on movies are coded messages",
    "The Bermuda Triangle is a portal to another dimension"
};

// Array of factors that can be mixed into theories
const char *factors[MAX_FACTORS] = {
    "government cover-up",
    "ancient prophecies",
    "global elites",
    "secret societies",
    "strange coincidences"
};

// Function to generate a random number between min and max
int random_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to create a random conspiracy theory
void generate_theory(ConspiracyTheory *ct) {
    int theory_index = random_int(0, MAX_THEORIES - 1);
    int num_factors = random_int(1, MAX_FACTORS);

    // Compose the conspiracy theory
    snprintf(ct->theory, MAX_BUFFER, "Theory: %s. This is due to ", basic_theories[theory_index]);
    
    // Add random factors to the theory
    for (int i = 0; i < num_factors; i++) {
        int factor_index;
        do {
            factor_index = random_int(0, MAX_FACTORS - 1);
        } while (strstr(ct->theory, factors[factor_index]));  // Avoid duplicates
        strncat(ct->theory, factors[factor_index], MAX_BUFFER - strlen(ct->theory) - 1);
        if (i < num_factors - 1) {
            strncat(ct->theory, " and ", MAX_BUFFER - strlen(ct->theory) - 1);
        }
    }
    strncat(ct->theory, ".", MAX_BUFFER - strlen(ct->theory) - 1);
}

// Function to ask the user if they want to keep generating theories
int continue_generating() {
    char response[MAX_BUFFER];
    printf("Would you like to generate another conspiracy theory? (yes/no): ");
    fgets(response, MAX_BUFFER, stdin);
    response[strcspn(response, "\n")] = 0;  // Remove trailing newline

    return (strcmp(response, "yes") == 0);
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    ConspiracyTheory ct;

    printf("Welcome to the Conspiracy Theory Generator!\n");

    do {
        generate_theory(&ct);
        printf("%s\n", ct.theory);
    } while (continue_generating());

    printf("Thank you for using the Conspiracy Theory Generator!\n");
    return 0;
}