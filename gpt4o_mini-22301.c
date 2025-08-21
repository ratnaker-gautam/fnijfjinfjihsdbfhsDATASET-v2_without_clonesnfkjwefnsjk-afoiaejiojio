//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_FACTS 20
#define MAX_LENGTH 256

const char* agents[] = {
    "aliens", "government officials", "lizard people", "big corporations",
    "secret societies", "time travelers", "AI overlords", "celebrities",
    "secret military", "the Illuminati"
};

const char* actions[] = {
    "control", "manipulate", "observe", "surveil", "distract", 
    "infiltrate", "brainwash", "corrupt", "silence", "steal"
};

const char* objects[] = {
    "the weather", "social media", "global economics", "our dreams",
    "the food supply", "the education system", "healthcare", 
    "the internet", "politics", "currency"
};

const char* reasons[] = {
    "to keep us docile", "to rule the world", "to prevent the truth from surfacing",
    "to harvest our data", "to maintain power", "to create new realities", 
    "to gain ultimate control", "to develop secret technologies", 
    "to distract us from the real issues", "to prepare for a new world order"
};

void generateTheory(char* theory, size_t len) {
    int agentIdx = rand() % (sizeof(agents) / sizeof(agents[0]));
    int actionIdx = rand() % (sizeof(actions) / sizeof(actions[0]));
    int objectIdx = rand() % (sizeof(objects) / sizeof(objects[0]));
    int reasonIdx = rand() % (sizeof(reasons) / sizeof(reasons[0]));

    snprintf(theory, len, "The %s are trying to %s %s %s.", 
             agents[agentIdx], actions[actionIdx], objects[objectIdx], reasons[reasonIdx]);
}

void printThankfulMessage() {
    printf("Thank you for taking the time to explore the deep and mysterious world of conspiracy theories!\n");
    printf("Let us unravel the tales that may not be what they seem...\n\n");
}

int main() {
    srand(time(NULL));
    printThankfulMessage();

    char theories[MAX_THEORIES][MAX_LENGTH];

    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(theories[i], MAX_LENGTH);
    }

    printf("Here are some intriguing conspiracy theories for your consideration:\n");
    for (int i = 0; i < MAX_THEORIES; i++) {
        printf("%d. %s\n", i + 1, theories[i]);
    }

    printf("\nRemember, the truth might be stranger than fiction!\n");
    printf("Thank you for participating in this exploration of ideas!\n");

    return 0;
}