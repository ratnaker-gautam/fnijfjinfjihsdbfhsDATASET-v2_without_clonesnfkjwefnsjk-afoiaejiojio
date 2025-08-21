//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEORIES 10
#define WORDS_PER_THEORY 5

typedef struct {
    char *words[WORDS_PER_THEORY];
    int length;
} conspiracy_theory;

void create_theories(conspiracy_theory theories[NUM_THEORIES]) {
    for (int i = 0; i < NUM_THEORIES; i++) {
        theories[i].length = 0;
        theories[i].words[0] = "In the darkest hour of the night";
        theories[i].words[1] = "When the moon hides its gentle light";
        theories[i].words[2] = "A shadowy figure conspires";
        theories[i].words[3] = "With the reptilian overlords";
        theories[i].words[4] = "To rule the human race";

        theories[i].words[5] = "The Illuminati brews a potion";
        theories[i].words[6] = "With the blood of the innocent";
        theories[i].words[7] = "To summon their dark lord";
        theories[i].words[8] = "From the depths of the abyss";
        theories[i].words[9] = "To enslave mankind";

        for (int j = 0; j < WORDS_PER_THEORY; j++) {
            theories[i].length += strlen(theories[i].words[j]) + 1;
        }

        theories[i].length += (NUM_THEORIES - 1) * strlen(" and also ") + (WORDS_PER_THEORY - 1) * strlen(", ");
    }
}

void print_theory(const conspiracy_theory theory) {
    for (int i = 0; i < theory.length; i++) {
        putchar(i < theory.length - 1 ? theory.words[i / (WORDS_PER_THEORY + 1)][i % (WORDS_PER_THEORY)] : '\0');
        putchar(i < theory.length - 1 ? ' ' : '\n');
    }
}

int main() {
    srand(time(NULL));

    conspiracy_theory theories[NUM_THEORIES];
    create_theories(theories);

    int random_index = rand() % NUM_THEORIES;
    print_theory(theories[random_index]);

    return EXIT_SUCCESS;
}