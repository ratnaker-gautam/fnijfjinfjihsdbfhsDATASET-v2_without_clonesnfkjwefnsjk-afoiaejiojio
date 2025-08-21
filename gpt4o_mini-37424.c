//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 20
#define MAX_LENGTH 256
#define MAX_BUFF 512

const char *elements[] = {
    "aliens", "Illuminati", "reptilians", "Bigfoot", "government", "5G towers",
    "secret societies", "New World Order", "time travelers", "secret labs",
    "brainwashing", "chemtrails", "fake news", "doppelgängers", "Zodiac signs",
    "ancient civilizations", "ghosts", "space lizard people", "Mind Control",
    "Pyramids"
};

const char *actions[] = {
    "control", "manipulate", "monitor", "distract", "exploit", "experiment", 
    "cover up", "infiltrate", "influence", "collude", "brainwash", "enslave",
    "suppress", "invade", "intercept", "corrupt"
};

const char *results[] = {
    "world events", "your mind", "natural resources", "the economy", "population",
    "technology advancements", "popular opinion", "future outcomes", 
    "destinies", "human evolution", "global power structures", 
    "historical truths", "religious beliefs", "climate change policies",
    "social justice movements", "cultural narratives"
};

void generateTheory(char *buffer, size_t size) {
    int element1_index = rand() % (sizeof(elements) / sizeof(elements[0]));
    int element2_index = rand() % (sizeof(elements) / sizeof(elements[0]));
    int action_index = rand() % (sizeof(actions) / sizeof(actions[0]));
    int result_index = rand() % (sizeof(results) / sizeof(results[0]));
    
    snprintf(buffer, size, "The theory states that %s are using %s to %s %s.", 
             elements[element1_index], elements[element2_index], 
             actions[action_index], results[result_index]);
}

void displayTheory(char *theory) {
    printf("%s\n", theory);
}

void configureGenerator() {
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a new theory...\n");
    
    while (getchar() != '\n');  // Wait for the user to press Enter
}

int main() {
    srand((unsigned int) time(NULL));
    char theory[MAX_BUFF];

    configureGenerator();

    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(theory, sizeof(theory));
        displayTheory(theory);
        printf("Press Enter to generate another theory, or type 'q' to quit...\n");

        if (getchar() == 'q') {
            break;
        }

        while (getchar() != '\n'); // clear buffer for the next input
    }

    printf("Thank you for using the Random Conspiracy Theory Generator!\n");
    return 0;
}