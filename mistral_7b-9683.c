//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEORIES 10
#define MAX_THEORY_LENGTH 100

// Conspiracy theory structures
typedef struct {
    char theory[MAX_THEORY_LENGTH];
    int probability;
} ConspiracyTheory;

ConspiracyTheory theories[NUM_THEORIES] = {
    {"The moon landing was faked.", 50},
    {"The Illuminati control the world.", 60},
    {"Reptilian aliens rule the Earth.", 35},
    {"The US government orchestrated 9/11.", 45},
    {"Elvis Presley is still alive.", 15},
    {"The Flat Earth theory is true.", 20},
    {"The JFK assassination was a CIA plot.", 40},
    {"The pyramids were built by extraterrestrials.", 30},
    {"The Roswell incident involved an alien spacecraft.", 55},
    {"The Bermuda Triangle is a portal to another dimension.", 25}
};

int main(void) {
    srand(time(NULL));
    int random_index;
    int random_probability;

    while (1) {
        random_index = rand() % NUM_THEORIES;
        random_probability = theories[random_index].probability;

        printf("\nRandom Conspiracy Theory: %s\n", theories[random_index].theory);
        printf("Probability: %d%%\n", random_probability);

        if (rand() % 100 < random_probability) {
            printf("Evidence found supporting this theory!\n");
        } else {
            printf("No evidence found.\n");
        }

        printf("\nPress any key to generate another theory...\n");
        getchar();
        system("clear"); // Unix/Linux, use 'cls' for Windows
    }

    return 0;
}