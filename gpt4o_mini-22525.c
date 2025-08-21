//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

const char *establishments[] = {
    "the government", 
    "big tech companies", 
    "NASA", 
    "the media", 
    "aliens", 
    "international bankers", 
    "secret societies", 
    "pharmaceutical corporations"
};

const char *events[] = {
    "the moon landing", 
    "the COVID-19 pandemic", 
    "the fall of the Berlin Wall", 
    "the invention of the smartphone", 
    "the 2008 financial crisis", 
    "climate change", 
    "the assassination of JFK", 
    "the rise of social media"
};

const char *mannerisms[] = {
    "were actually created to distract us", 
    "are all interconnected", 
    "are merely a smokescreen", 
    "are being exaggerated deliberately", 
    "hide a greater truth", 
    "were orchestrated by shadowy figures", 
    "are a result of alien interference", 
    "are meant to control the population"
};

const char *conclusions[] = {
    "to suppress our freedom.", 
    "to sell more products.", 
    "to enforce a new world order.", 
    "to keep the truth hidden from the masses.", 
    "to control our minds.", 
    "to manipulate financial markets.", 
    "to test new technologies on the populace.", 
    "to prevent humanity from evolving."
};

void generate_conspiracy_theory() {
    int e_index = rand() % (sizeof(establishments) / sizeof(establishments[0]));
    int event_index = rand() % (sizeof(events) / sizeof(events[0]));
    int m_index = rand() % (sizeof(mannerisms) / sizeof(mannerisms[0]));
    int c_index = rand() % (sizeof(conclusions) / sizeof(conclusions[0]));

    printf("Conspiracy Theory %d:\n", rand() % 1000);
    printf("It is believed that %s has orchestrated %s, and these events %s %s\n\n", 
           establishments[e_index], events[event_index], mannerisms[m_index], conclusions[c_index]);
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating some wild conspiracy theories...\n\n");

    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy_theory();
    }

    return 0;
}