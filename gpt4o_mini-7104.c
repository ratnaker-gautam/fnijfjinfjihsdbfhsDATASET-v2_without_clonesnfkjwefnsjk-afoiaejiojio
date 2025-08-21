//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_ELEMENTS 5
#define MAX_LENGTH 256

typedef struct {
    char *description;
} Theory;

const char *elements[MAX_ELEMENTS] = {
    "aliens",
    "lizard people",
    "the government",
    "Bigfoot",
    "the moon landing"
};

Theory theories[MAX_THEORIES];

void initialize_theories() {
    theories[0].description = "The moon landing was staged by " 
                                "the government to distract from their ties to ";
    theories[1].description = "Bigfoot is actually a government experiment "
                                "to create a super soldier with the DNA of ";
    theories[2].description = "Aliens are not just visiting; they are "
                                "actually controlling politicians and ";
    theories[3].description = "The lizard people are planning to invade Earth and "
                                "they're working with ";
    theories[4].description = "Time travel is real, and it's being used to "
                                "alter history by ";
    theories[5].description = "The pyramids were built by ancient astronauts "
                                "from ";
    theories[6].description = "7G technology will make you see the truth of ";
    theories[7].description = "The Great Wall of China is a giant antenna, "
                                "and its purpose is to communicate with ";
    theories[8].description = "The flat earth theory is perpetuated by ";
    theories[9].description = "Every pop song is a coded message from ";

}

const char* random_element() {
    return elements[rand() % MAX_ELEMENTS];
}

void generate_theory() {
    int theory_index = rand() % MAX_THEORIES;
    printf("%s%s.\n", theories[theory_index].description, random_element());
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initialize_theories(); // Initialize theories

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Generating random conspiracy theories...\n\n");

    for (int i = 0; i < 5; i++) { // Generate 5 random theories
        generate_theory();
    }

    printf("\nDisclaimer: The conspiracy theories generated here are purely fictional.\n");
    return 0;
}