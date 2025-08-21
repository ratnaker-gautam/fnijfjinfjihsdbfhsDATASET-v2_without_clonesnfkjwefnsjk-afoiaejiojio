//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 256
#define NUM_THEORIES 5
#define MAX_FACTS 5

char *themes[] = {
    "the moon landing",
    "reptilian overlords",
    "the location of Atlantis",
    "the secret to eternal youth",
    "alien life forms"
};

char *facts[NUM_THEORIES][MAX_FACTS] = {
    {"was staged by a film crew.",
     "was actually an art project by famous artists.",
     "involved time travelers from the future.",
     "was conducted in a secret underground facility.",
     "was filmed in a theme park."},
  
    {"are actually friendly creatures in disguise.",
     "have been living among us for centuries.",
     "enjoy our television shows.",
     "actually help us with climate change.",
     "are waiting to share their technology with humanity."},
  
    {"is located in the Bermuda Triangle.",
     "was hidden by the government to keep its magic safe.",
     "is flourishing underground.",
     "is just a really big garden.",
     "exists in another dimension."},
  
    {"can be achieved by meditation and yoga.",
     "is found in the recipe of pizza.",
     "is simply a state of mind.",
     "includes frequent hugs.",
     "is the result of good communication."},
  
    {"is being studied in plain sight.",
     "is tied to ancient trees.",
     "can be harnessed through laughter.",
     "is closely related to the concept of love.",
     "is revealed in the way we treat each other."}
};

void generateTheory() {
    int themeIndex = rand() % NUM_THEORIES;
    int factIndex = rand() % MAX_FACTS;

    printf("Conspiracy Theory:\n");
    printf("Did you know that %s %s\n", themes[themeIndex], facts[themeIndex][factIndex]);
    printf("\n");
}

int main() {
    srand(time(NULL));  // Seed randomness with current time

    printf("Welcome to the C Random Conspiracy Theory Generator!\n");
    printf("Generating some peaceful and whimsical conspiracy theories...\n");
    printf("=====================================================\n");

    for(int i = 0; i < 10; i++) {
        generateTheory();
    }

    printf("Thanks for using the Conspiracy Theory Generator!\n");
    return 0;
}