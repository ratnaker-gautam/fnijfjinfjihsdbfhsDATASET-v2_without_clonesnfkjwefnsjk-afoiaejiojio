//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

const char *keywords[] = {
    "aliens", "government", "lizard people", "Illuminati", 
    "5G", "Big Pharma", "psychic mind control", "fake news", 
    "time travelers", "secret societies"
};

const char *outcomes[] = {
    "are manipulating our thoughts.", 
    "control the weather through HAARP.", 
    "have infiltrated every major world leader.", 
    "use subliminal messages in media.",
    "are responsible for the pandemic.", 
    "are observing us through our devices.", 
    "hide the truth about UFOs in plain sight.",
    "are orchestrating a global reset.",
    "have technology that can reverse time.", 
    "want to enslave humanity!"
};

const char *locations[] = {
    "in Area 51.", 
    "in the heart of London.", 
    "underneath the Bermuda Triangle.", 
    "within the Vatican.", 
    "in the depths of the Amazon rainforest.", 
    "in a secret base on the moon.", 
    "right beneath our feet.", 
    "inside the Great Pyramid of Giza.", 
    "in the ocean trenches.", 
    "inside the Matrix."
};

const char *actions[] = {
    "They are planting chips in vaccines.",
    "They are controlling our minds with music.",
    "They are rewriting history books.",
    "They are hiding advanced technology.",
    "They are poisoning our water supply.",
    "They are controlling the economy.",
    "They are staging false flag operations.",
    "They are altering the climate to induce panic.",
    "They are using celebrities as puppets.",
    "They are reshaping our perception of reality."
};

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(char *theory) {
    // Seed random number generator
    srand(time(NULL));
    
    // Randomly select parts of the conspiracy theory
    const char *keyword = keywords[rand() % (sizeof(keywords) / sizeof(keywords[0]))];
    const char *outcome = outcomes[rand() % (sizeof(outcomes) / sizeof(outcomes[0]))];
    const char *location = locations[rand() % (sizeof(locations) / sizeof(locations[0]))];
    const char *action = actions[rand() % (sizeof(actions) / sizeof(actions[0]))];

    // Build the conspiracy theory string
    snprintf(theory, MAX_LENGTH, 
        "The theory claims that %s %s %s %s", 
        keyword, outcome, location, action);
}

int main() {
    char conspiracy_theory[MAX_LENGTH];
    
    printf("=== Random Conspiracy Theory Generator ===\n");
    printf("Here's your unique theory:\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy_theory(conspiracy_theory);
        printf("%d: %s\n", i + 1, conspiracy_theory);
    }

    printf("\n=== End of Theories ===\n");
    return 0;
}