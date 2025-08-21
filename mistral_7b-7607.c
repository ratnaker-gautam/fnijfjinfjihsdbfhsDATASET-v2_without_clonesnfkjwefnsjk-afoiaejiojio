//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define THEORIES_COUNT 10
#define WORDS_COUNT 10

const char *conspiracy_theories[THEORIES_COUNT] = {
    "They control the weather with chemtrails!",
    "The moon landing was faked!",
    "The illuminati is manipulating world events!",
    "The elites drink the blood of the innocent!",
    "The government is hiding aliens!",
    "The fluoride in water is a mind control agent!",
    "The pyramids were built by extraterrestrials!",
    "The Bermuda Triangle is a portal to another dimension!",
    "The Rothschilds rule the world!",
    "The Freemasons are the real power behind the throne!"
};

const char *words[WORDS_COUNT] = {
    "lizard",
    "reptilian",
    "illuminati",
    "elite",
    "government",
    "alien",
    "mind control",
    "chemtrails",
    "blood",
    "portal"
};

int main(void) {
    srand(time(NULL));
    int i, j;

    printf("In the mystical realm of the\nunseen,\nconspiracy theories\ndance in the shadows,\nwhispering dark\nsecrets to those\nwho dare to listen.\n\n");

    for (i = 0; i < 3; i++) {
        int theory_index = rand() % THEORIES_COUNT;
        printf("%s ", conspiracy_theories[theory_index]);

        for (j = 0; j < 3; j++) {
            int word_index = rand() % WORDS_COUNT;
            printf("%s ", words[word_index]);
        }
        printf("\n");
    }

    printf("\nBehold, dear reader, the\nconspiracy theory\nthat will change your\nlife forever!\n\n");

    int final_theory_index = rand() % THEORIES_COUNT;
    printf("%s ", conspiracy_theories[final_theory_index]);

    for (j = 0; j < 5; j++) {
        int word_index = rand() % WORDS_COUNT;
        printf("%s ", words[word_index]);
    }

    printf("\nLong live the conspiracy theories!\n");

    return EXIT_SUCCESS;
}