//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 200

char* get_random_element(char* list[], int count) {
    return list[rand() % count];
}

void generate_conspiracy_theory() {
    char* subjects[] = {
        "the moon landing",
        "global warming",
        "the Illuminati",
        "Bigfoot",
        "the Bermuda Triangle",
        "vaccines",
        "the JFK assassination",
        "WiFi signals",
        "area 51",
        "the Loch Ness Monster"
    };
    
    char* actors[] = {
        "the government",
        "aliens",
        "lizard people",
        "scientists",
        "the media",
        "celebrities",
        "the military",
        "tech companies",
        "pharmaceutical companies",
        "the 1%"
    };

    char* motives[] = {
        "to control the population",
        "to gain unlimited power",
        "to hide advanced technology",
        "to manipulate the economy",
        "to prepare for an alien invasion",
        "to keep humanity from discovering the truth",
        "to create a false narrative",
        "to distract us from the real issues",
        "to eradicate a certain demographic",
        "to profit from fear"
    };

    char* consequences[] = {
        "the end of the world as we know it",
        "an era of tyranny and oppression",
        "an influx of misinformation",
        "a new world order",
        "the rise of super soldiers",
        "the eradication of free will",
        "human extinction",
        "universal surveillance",
        "the collapse of civilization",
        "the awakening of the sleeping masses"
    };

    char theory[MAX_LENGTH];

    snprintf(theory, sizeof(theory), 
             "Did you know that %s was faked by %s %s? This act was done %s, leading to %s.",
             get_random_element(subjects, MAX_THEORIES),
             get_random_element(actors, MAX_THEORIES),
             get_random_element(actors, MAX_THEORIES),
             get_random_element(motives, MAX_THEORIES),
             get_random_element(consequences, MAX_THEORIES));

    printf("\nConspiracy Theory:\n%s\n", theory);
}

int main() {
    srand(time(NULL));
    
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Get ready to unveil the hidden truths lurking in the shadows...\n");

    for (int i = 0; i < 5; i++) {
        generate_conspiracy_theory();
        printf("--------------------------------------------------------\n");
    }

    printf("Thank you for using the Random Conspiracy Theory Generator. Stay vigilant!\n");
    return 0;
}