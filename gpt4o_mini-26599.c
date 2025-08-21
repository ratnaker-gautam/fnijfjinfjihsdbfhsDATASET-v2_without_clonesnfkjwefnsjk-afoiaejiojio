//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEMES 5
#define NUM_CHARACTERS 5
#define NUM_LOCATIONS 5
#define NUM_PLOTS 5

const char* themes[NUM_THEMES] = {
    "aliens are in control",
    "the moon landing was staged",
    "time travel experiments are real",
    "the government is surveilling our thoughts",
    "bigfoot is actually a government agent"
};

const char* characters[NUM_CHARACTERS] = {
    "a talking cat",
    "a rogue AI that knows too much",
    "a retired spy with a secret past",
    "an interdimensional traveler",
    "a cryptozoologist on a mission"
};

const char* locations[NUM_LOCATIONS] = {
    "in an abandoned warehouse",
    "deep under the ocean",
    "in a shadowy corner of the internet",
    "on the dark side of the moon",
    "in a remote Himalayan temple"
};

const char* plots[NUM_PLOTS] = {
    "to control the world’s emotions",
    "to hide the truth about ancient civilizations",
    "to create a superhuman race",
    "to steal mankind’s history",
    "to prevent us from discovering alternate realities"
};

void generate_conspiracy_theory() {
    srand(time(NULL)); // Seed the random number generator
    
    // Generate random indexes for each category
    int theme_index = rand() % NUM_THEMES;
    int character_index = rand() % NUM_CHARACTERS;
    int location_index = rand() % NUM_LOCATIONS;
    int plot_index = rand() % NUM_PLOTS;

    // Constructing the conspiracy theory
    printf("Alert! Here’s a newly uncovered conspiracy theory:\n");
    printf("It's said that %s, %s %s %s! \n\n", 
           characters[character_index], 
           themes[theme_index], 
           "located", 
           locations[location_index]);
    printf("This plan is believed to be orchestrated %s!\n", 
           plots[plot_index]);
}

int main() {
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Are you ready to uncover the truth? Let's begin!\n\n");
    
    // Loop to generate multiple theories
    for (int i = 0; i < 5; i++) {
        generate_conspiracy_theory();
    }

    printf("Thank you for using the conspiracy theory generator! Remember, the truth is out there...\n");
    return 0;
}