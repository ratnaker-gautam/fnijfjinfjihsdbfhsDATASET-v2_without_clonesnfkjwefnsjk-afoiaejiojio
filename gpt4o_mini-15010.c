//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_PARTS 5

// Structure for parts of conspiracy theories
typedef struct {
    char *subject;
    char *action;
    char *agent;
    char *location;
    char *timeframe;
} TheoryPart;

// Function to initialize the parts of the conspiracy theories
void init_theory_parts(TheoryPart *theories) {
    theories[0] = (TheoryPart){"Cats", "control the economy", "Illuminati", "suburban homes", "in the morning"};
    theories[1] = (TheoryPart){"Aliens", "infiltrate our minds", "geese", "the moon", "every second Tuesday"};
    theories[2] = (TheoryPart){"Pineapples", "are secretly spies", "the shadow government", "grocery stores", "at midnight"};
    theories[3] = (TheoryPart){"Coffee", "contains hidden messages", "squirrels", "coffee shops", "during the weekend"};
    theories[4] = (TheoryPart){"Rainbows", "are portals", "old wizards", "under bridges", "once a year"};
    theories[5] = (TheoryPart){"Sneezes", "trigger government surveillance", "the NSA", "high schools", "after the first snow"};
    theories[6] = (TheoryPart){"Grass", "is a plant conspiracy", "giant beetles", "farmlands", "when the sun sets"};
    theories[7] = (TheoryPart){"Dogs", "know our secrets", "aliens in disguise", "dog parks", "every leap year"};
    theories[8] = (TheoryPart){"Jellybeans", "are mind control devices", "the candy industry", "children's birthday parties", "by Halloween"};
    theories[9] = (TheoryPart){"Birds", "work for the government", "flying robots", "city parks", "once every blue moon"};
}

// Function to generate a random conspiracy theory
void generate_random_theory(TheoryPart *theories) {
    int random_index = rand() % MAX_THEORIES;
    
    printf("🌟 Conspiracy Theory of the Day! 🌟\n");
    printf("Did you know that %s %s? It's all orchestrated by %s at %s %s!\n\n",
           theories[random_index].subject,
           theories[random_index].action,
           theories[random_index].agent,
           theories[random_index].location,
           theories[random_index].timeframe);
}

int main() {
    srand(time(0)); // Seed random number generator

    TheoryPart theories[MAX_THEORIES];
    init_theory_parts(theories); // Initialize conspiracy theory parts

    printf("🎉 Welcome to the Conspiracy Theory Generator! 🎉\n");
    printf("Ready to uncover some wild theories? (Press Enter to continue...)\n");
    getchar(); // Wait for user input to proceed

    for (int i = 0; i < 5; i++) { // Generate 5 random theories
        generate_random_theory(theories);
    }

    printf("✨ Remember, the truth is out there, but it's also kinda silly! ✨\n");
    return 0;
}