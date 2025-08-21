//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


#define MAX_LENGTH 256
#define NUM_CATEGORIES 5
#define NUM_THEORIES 8

const char* categories[NUM_CATEGORIES] = {
    "Government",
    "Technology",
    "History",
    "Health",
    "Environment"
};

const char* government_theories[NUM_THEORIES] = {
    "The moon landing was staged by NASA with the help of Hollywood.",
    "The government is hiding the existence of aliens in Area 51.",
    "Fluoride in water is a mind-control agent used by world leaders.",
    "The assassination of JFK was orchestrated to cover up UFO secrets.",
    "The 9/11 attacks were an inside job to justify war in the Middle East.",
    "The CDC alters health statistics to control the population.",
    "Chemtrails are used by governments to manipulate the weather.",
    "The Earth is flat and government uses satellites to lie to the public."
};

const char* technology_theories[NUM_THEORIES] = {
    "AI was created by a secret society to control humanity.",
    "Smartphones are actually surveillance devices implanted by Google.",
    "The Internet was invented by the military to control information.",
    "WIFI waves can alter human DNA quietly over decades.",
    "Electric cars are a conspiracy to keep oil companies rich.",
    "Social media is a government tool for social engineering.",
    "The moon landing hoax was meant to distract from quantum computing research.",
    "Nanotechnology is being used to implant chips in our bodies without our consent."
};

const char* history_theories[NUM_THEORIES] = {
    "Dinosaurs were wiped out by a secret ancient civilization's technology.",
    "Napoleon Bonaparte never actually existed; he's a construct of history.",
    "The pyramids were built by aliens, not by human slaves.",
    "World War II was started by a secret society to gain control over Europe.",
    "Shakespeare was a front for several writers who wanted to stay anonymous.",
    "The Great Wall of China was built to keep monsters out.",
    "The Titanic was sunk by the Rothschild family to eliminate their rivals.",
    "The Library of Alexandria was destroyed to hide esoteric knowledge."
};

const char* health_theories[NUM_THEORIES] = {
    "Vaccines are a method of population control.",
    "Cancer is a cure that the pharmaceutical industry is hiding.",
    "The common cold virus was engineered to sell more medicine.",
    "Organic food is a ploy by farmers to charge more for basic products.",
    "Water has healing properties that the medical establishment conceals.",
    "Most diseases are fabricated to fuel the pharmaceutical industry.",
    "Supplements are a scam to sell overpriced pills.",
    "Exercise is actually a plot to distract people from real health issues."
};

const char* environment_theories[NUM_THEORIES] = {
    "Climate change is a hoax created by scientists for grant money.",
    "Global warming is a natural cycle that is exaggerated by the media.",
    "The ozone layer hole was fabricated to increase taxes globally.",
    "Pollution is purposely allowed to keep the population in check.",
    "Endangered species are fake to promote tourism.",
    "Geoengineering projects are being concealed to protect corporate interests.",
    "Plastic pollution is a myth created by the recycling industry.",
    "Nature is a distraction; the true environmental crisis is a lack of control."
};

const char** theory_collections[NUM_CATEGORIES] = {
    government_theories,
    technology_theories,
    history_theories,
    health_theories,
    environment_theories
};

void generate_conspiracy_theory() {
    srand(time(NULL)); // Seed random number generator
    int category_index = rand() % NUM_CATEGORIES; // Random category
    int theory_index = rand() % NUM_THEORIES; // Random theory

    printf("Category: %s\n", categories[category_index]);
    printf("Conspiracy Theory: %s\n", theory_collections[category_index][theory_index]);
}

int main() {
    char command[MAX_LENGTH];

    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Type 'generate' to create a new conspiracy theory or 'exit' to quit.\n");

    while (1) {
        printf("\n> ");
        fgets(command, MAX_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "generate") == 0) {
            generate_conspiracy_theory();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Conspiracy Theory Generator. Stay paranoid!\n");
            break;
        } else {
            printf("Unrecognized command. Please type 'generate' or 'exit'.\n");
        }
    }
    return 0;
}