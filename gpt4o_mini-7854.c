//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 50
#define BUFFER_SIZE 256

char *actors[MAX_ELEMENTS] = {
    "aliens", "government agents", "Bigfoot", "lizard people", "the Illuminati", 
    "secret societies", "time travelers", "clones", "AI overlords", 
    "ghosts", "supermarket owners", "mad scientists", "moon landing hoaxers", 
    "climate change deniers", "secret cults", "the media", "global bankers", 
    "extraterrestrials", "environmentalists", "cell phone manufacturers"
};

char *events[MAX_ELEMENTS] = {
    "the invention of the internet", "the moon landing", "the fall of the Berlin Wall",
    "9/11", "the COVID-19 pandemic", "the assassination of JFK", 
    "the rise of social media", "the launch of a new vaccine", 
    "the discovery of a new planet", "the stock market crash", 
    "the invention of microwave ovens", "the Boston Tea Party", 
    "the election of a controversial president", "the sinking of the Titanic",
    "the discovery of UFOs", "the invention of the atomic bomb", 
    "the formation of NATO", "the creation of the UN", "the rise of Bitcoin",
    "global warming"
};

char *motivations[MAX_ELEMENTS] = {
    "to control the world's population", "to hide the truth", 
    "to manipulate the economy", "to create chaos", "to test humanity", 
    "to monopolize technology", "to prevent freedom", "to reignite past conflicts", 
    "to hide advanced technologies", "to enforce surveillance", "to start a new world order", 
    "to distract from real issues", "to promote consumerism", "to establish dominance", 
    "to cover up past mistakes", "to profit from war", "to harness human energy",
    "to destroy the environment intentionally", "to distract from climate change", 
    "to gain military advantage"
};

void generate_conspiracy_theory(char *theory) {
    int actor_index = rand() % MAX_ELEMENTS;
    int event_index = rand() % MAX_ELEMENTS;
    int motivation_index = rand() % MAX_ELEMENTS;

    sprintf(theory, "Theory: %s orchestrated %s %s.", 
            actors[actor_index], events[event_index], motivations[motivation_index]);
}

int main() {
    srand(time(NULL));
    char theory[BUFFER_SIZE];

    printf("### Random Conspiracy Theory Generator ###\n");
    printf("You are about to unveil the secret, one theory at a time.\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy_theory(theory);
        printf("%d. %s\n", i + 1, theory);
    }

    printf("\n### Remember: Not everything is as it seems! ###\n");
    return 0;
}