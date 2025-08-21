//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_THEORIES 10
#define WORDS_PER_THEORY 5
#define MAX_LENGTH 50

char *theories[NUM_THEORIES][WORDS_PER_THEORY];

void init_theories() {
    theories[0][0] = "The moon landing was a hoax.";
    theories[0][1] = "The Illuminati controls the world.";
    theories[0][2] = "Lizard people rule the earth.";
    theories[0][3] = "The government is hiding alien technology.";
    theories[0][4] = "The pyramids were built by extraterrestrials.";

    theories[1][0] = "The JFK assassination was a conspiracy.";
    theories[1][1] = "The Mafia had a hand in 9/11.";
    theories[1][2] = "The U.S. government created AIDS.";
    theories[1][3] = "The CIA assassinated Marilyn Monroe.";
    theories[1][4] = "The moon landing was faked to hide a UFO sighting.";

    // Add more theories as needed
}

void print_theory() {
    int theory_index = rand() % NUM_THEORIES;
    int word_index = 0;

    printf("Conspiracy Theory: ");

    while (word_index < WORDS_PER_THEORY) {
        printf("%s ", theories[theory_index][word_index]);
        word_index++;

        if (word_index < WORDS_PER_THEORY) {
            printf("and ");
        }
    }

    printf(".\n");
}

int main() {
    srand(time(NULL));

    init_theories();

    int num_theories = 5;

    for (int i = 0; i < num_theories; i++) {
        print_theory();
    }

    return 0;
}