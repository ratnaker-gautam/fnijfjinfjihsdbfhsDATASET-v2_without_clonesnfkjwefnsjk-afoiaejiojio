//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define WORDS_COUNT 5

const char *conspiracy_theories[MAX_THEORIES] = {
    "The moon landing was faked!",
    "Reptilians control the world!",
    "The government is hiding the truth about Area 51!",
    "The Illuminati is manipulating world events!",
    "9/11 was an inside job!",
    "The Elite drink the blood of the young!",
    "The Flat Earth Society is right!",
    "The Loch Ness Monster is a government experiment!",
    "The Freemasons control the world's economy!",
    "The CIA invented crack cocaine!"
};

const char *conspiracy_words[WORDS_COUNT][3] = {
    {"Aliens", "UFOs", "Abductions"},
    {"Illuminati", "Masons", "New World Order"},
    {"Lizard", "Reptilian", "Draco"},
    {"Blood", "Sacrifice", "Rituals"},
    {"Area 51", "Roswell", "New Mexico"}
};

void generate_conspiracy_theory(void) {
    int i, j, length;
    char theory[100];

    srand(time(NULL));

    strcpy(theory, conspiracy_theories[rand() % MAX_THEORIES]);

    for (i = 0; i < WORDS_COUNT; i++) {
        j = rand() % 3;
        length = strlen(conspiracy_words[i][j]);

        strcat(theory, " ");
        strcat(theory, conspiracy_words[i][j]);
        strcat(theory, " ");
        strcat(theory, conspiracy_theories[rand() % MAX_THEORIES]);
        strcat(theory, " ");
        strcat(theory, conspiracy_words[i][(j + 1) % 3]);

        if (i != WORDS_COUNT - 1)
            strcat(theory, " and ");
    }

    printf("%s\n", theory);
}

int main() {
    int i;

    for (i = 0; i < 10; i++) {
        generate_conspiracy_theory();
    }

    return 0;
}