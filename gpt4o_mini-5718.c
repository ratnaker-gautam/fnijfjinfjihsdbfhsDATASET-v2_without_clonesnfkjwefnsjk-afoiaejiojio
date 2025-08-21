//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_STR_LEN 256

const char *groups[] = {
    "lizard people", "aliens", "Illuminati", "rabbits in disguise", 
    "Martians", "the Knights Templar", "flat-Earthers", "time travelers"
};

const char *events[] = {
    "the moon landing", "the assassination of JFK", "the invention of the microwave oven", 
    "the disappearance of Amelia Earhart", "the sinking of the Titanic", "the COVID-19 pandemic", 
    "the Roswell incident", "the rise of TikTok"
};

const char *notions[] = {
    "control the population", "communicate with dolphins", "hide the truth about time travel",
    "alter human DNA", "influence global technology", "steal our thoughts", "sabotage natural foods",
    "enslave humanity"
};

const char *quirky_items[] = {
    "pasta", "toaster ovens", "rubber ducks", "cats wearing hats", 
    "left-handed coffee mugs", "socks without partners", "glow-in-the-dark stickers", 
    "tinfoil hats"
};

void generate_theory(char *theory) {
    // Randomly choose elements to construct the theory
    const char *group = groups[rand() % (sizeof(groups) / sizeof(groups[0]))];
    const char *event = events[rand() % (sizeof(events) / sizeof(events[0]))];
    const char *notion = notions[rand() % (sizeof(notions) / sizeof(notions[0]))];
    const char *quinky_item = quirky_items[rand() % (sizeof(quirky_items) / sizeof(quirky_items[0]))];

    // Assemble the conspiracy theory
    snprintf(theory, MAX_STR_LEN, "There is a theory that %s orchestrated %s to %s using %s as their main tool.", group, event, notion, quinky_item);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    char theory[MAX_STR_LEN];
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating a unique conspiracy theory...\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(theory);
        printf("Theory %d: %s\n", i + 1, theory);
    }

    printf("\nEnd of bizarre conspiracy theories.\n");
    return 0;
}