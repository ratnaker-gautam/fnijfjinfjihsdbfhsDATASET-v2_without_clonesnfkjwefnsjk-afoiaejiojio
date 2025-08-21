//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 256
#define NUM_THEMES 5
#define NUM_AGENTS 5
#define NUM_KNOWLEDGE 5
#define NUM_EVENTS 5

// Arrays holding elements of the conspiracy theory
const char *themes[NUM_THEMES] = {
    "government surveillance",
    "extraterrestrial presence",
    "ancient civilizations",
    "time travel experiments",
    "secret societies"
};

const char *agents[NUM_AGENTS] = {
    "the Illuminati",
    "the Freemasons",
    "big pharmaceutical companies",
    "the CIA",
    "a shadowy cabal of billionaires"
};

const char *knowledge[NUM_KNOWLEDGE] = {
    "mind control techniques",
    "ancient rituals that bind the soul",
    "the truth about the moon landing",
    "the actual purpose of Area 51",
    "how vaccines are a form of population control"
};

const char *events[NUM_EVENTS] = {
    "the assassination of JFK",
    "the disappearance of the Malaysian Airlines Flight 370",
    "the Roswell incident",
    "the Chernobyl disaster",
    "the economic collapse of 2008"
};

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(char *buffer) {
    int theme_index = rand() % NUM_THEMES;
    int agent_index = rand() % NUM_AGENTS;
    int knowledge_index = rand() % NUM_KNOWLEDGE;
    int event_index = rand() % NUM_EVENTS;

    // Building the conspiracy theory
    snprintf(buffer, MAX_LENGTH,
        "THEORY: The event '%s' was orchestrated by %s as a way to divert public attention from %s. "
        "In the shadows of this occurrence, they are utilizing %s to further control the population.",
        events[event_index],
        agents[agent_index],
        knowledge[knowledge_index],
        themes[theme_index]
    );
}

// Main function
int main() {
    srand(time(NULL));  // Seed the random number generator
    char conspiracy_theory[MAX_LENGTH];

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Let's spread some awareness...\n\n");

    // Generate and display random conspiracy theories
    while (1) {
        printf("Generating a new conspiracy theory...\n");
        generate_conspiracy_theory(conspiracy_theory);
        printf("%s\n", conspiracy_theory);
        printf("\nPress Enter to generate another theory or type 'exit' to quit: ");

        // Capture user input for continuation
        char buffer[10];
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, "exit\n") == 0) {
            break;
        }
    }

    printf("Thank you for using the Random Conspiracy Theory Generator. Stay curious!\n");
    return 0;
}