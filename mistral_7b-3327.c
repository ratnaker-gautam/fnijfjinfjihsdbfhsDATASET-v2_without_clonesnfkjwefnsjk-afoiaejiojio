//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEORIES 10
#define MAX_WORD_LEN 20
#define NUM_WORDS_PER_THEORY 5

const char *conspiracy_theories[NUM_THEORIES] = {
    "The moon landing was faked.",
    "The Illuminati control the world.",
    "Reptilians live among us.",
    "The government is hiding alien technology.",
    "The New World Order is coming.",
    "The RFID chip in your phone is tracking you.",
    "The pyramids were built by extraterrestrials.",
    "The flat Earth conspiracy is the truth.",
    "The elites drink the blood of the innocent.",
    "The Freemasons control the weather."
};

const char *words[NUM_WORDS_PER_THEORY][MAX_WORD_LEN] = {
    {"secret", "society", "meeting", "agenda", "conspiracy"},
    {"government", "agents", "mind-control", "brainwashing", "assassination"},
    {"reptilian", "royal", "bloodline", "interdimensional", "infiltrators"},
    {"alien", "spacecraft", "landing", "crash", "cover-up"},
    {"new", "world", "order", "global", "governance"},
    {"tracking", "surveillance", "privacy", "invasion", "violation"},
    {"pyramids", "ancient", "egyptians", "astronauts", "engineers"},
    {"flat", "earth", "conspiracy", "theorists", "truthers"},
    {"blood", "sacrifice", "rituals", "drinking", "consumption"},
    {"weather", "manipulation", "engineering", "control", "modification"}
};

void generate_theory(void) {
    int i, j;
    int num_words = NUM_WORDS_PER_THEORY;
    int word_len = MAX_WORD_LEN;

    printf("Theory %d:\n", (int)(rand() % NUM_THEORIES + 1));
    printf("%s\n", conspiracy_theories[(int)(rand() % NUM_THEORIES)]);

    for (i = 0; i < num_words; i++) {
        printf("%s ", words[(int)(rand() % NUM_WORDS_PER_THEORY)][(int)(rand() % (MAX_WORD_LEN + 1) - 1)]);
        if (i < num_words - 1) {
            printf("and ");
        }
    }

    printf(".\n");
}

int main(void) {
    int i;
    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        generate_theory();
    }

    return 0;
}