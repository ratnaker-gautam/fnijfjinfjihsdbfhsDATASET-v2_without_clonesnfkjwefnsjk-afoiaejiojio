//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_STRING_LENGTH 256

const char *conspirators[] = {"aliens", "secret societies", "golden owls", "big corporations", "ancient astronauts", "the Illuminati", "time travelers", "shadow governments", "Kangaroos", "robots"};
const char *events[] = {"the moon landing", "the assassination of JFK", "the disappearance of Amelia Earhart", "the rise of social media", "the invention of the internet", "the Y2K scare", "the climate change debate", "the COVID-19 pandemic", "the 2020 election", "the launch of the latest smartphone"};
const char *locations[] = {"Antarctica", "Area 51", "the Bermuda Triangle", "the Amazon rainforest", "Mount Shasta", "the Great Wall of China", "the pyramids of Giza", "Stonehenge", "the depths of the ocean", "the dark side of the moon"};
const char *secret_sources[] = {"ancient manuscripts", "leaked government documents", "whistleblowers", "psychics", "quantum computers", "vintage newspaper articles", "artifacts from Mars", "interviews with the lost tribe", "satellite images", "submarine logs"};

typedef struct {
    char theory[MAX_STRING_LENGTH];
} Theory;

Theory theories[MAX_THEORIES];

void generate_random_theory(Theory *theory) {
    int conspirator_index = rand() % (sizeof(conspirators) / sizeof(conspirators[0]));
    int event_index = rand() % (sizeof(events) / sizeof(events[0]));
    int location_index = rand() % (sizeof(locations) / sizeof(locations[0]));
    int source_index = rand() % (sizeof(secret_sources) / sizeof(secret_sources[0]));
    
    snprintf(theory->theory, MAX_STRING_LENGTH, "The %s is merely a cover-up orchestrated by %s. Evidence suggests that %s took place in %s, based on %s.",
             events[event_index], conspirators[conspirator_index], events[event_index], locations[location_index], secret_sources[source_index]);
}

void generate_theories() {
    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_random_theory(&theories[i]);
    }
}

void print_theories() {
    for (int i = 0; i < MAX_THEORIES; i++) {
        printf("Conspiracy Theory %d: %s\n\n", i + 1, theories[i].theory);
    }
}

int main() {
    srand((unsigned int)time(NULL));
    
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating %d random conspiracy theories...\n\n", MAX_THEORIES);
    
    generate_theories();
    print_theories();
    
    return 0;
}