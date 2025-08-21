//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define THEORIES_COUNT 10

typedef struct {
    char theory[100];
} Theory;

int main(void) {
    srand(time(NULL));

    Theory theories[THEORIES_COUNT] = {
        {"The moon landing was faked.",},
        {"The Illuminati controls the world.",},
        {"9/11 was an inside job.",},
        {"The lizard people rule the earth.",},
        {"The fluoride in water is a mind control agent.",},
        {"The pyramids were built by aliens.",},
        {"The government is hiding the existence of Bigfoot.",},
        {"The Paul is dead theory is true.",},
        {"The CIA invented crack cocaine.",},
        {"The flat earth theory is correct."}
    };

    Theory* current_theory = theories;

    printf("Here's your conspiracy theory for today:\n");
    printf("%s\n", current_theory->theory);

    current_theory++;

    if (current_theory >= &theories[THEORIES_COUNT]) {
        current_theory = theories;
    }

    while (1) {
        printf("\nPress any key to get a new conspiracy theory...\n");
        getchar();
        printf("%s\n", current_theory->theory);
        current_theory++;

        if (current_theory >= &theories[THEORIES_COUNT]) {
            current_theory = theories;
        }
    }

    return 0;
}