//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 10
#define WORDS_COUNT 20

const char *conspiracy_themes[] = {
    "Illuminati",
    "Moon landing",
    "Reptilian overlords",
    "Area 51",
    "JFK assassination",
    "9/11 attacks",
    "Flat Earth",
    "Chemtrails",
    "Lizard people",
    "New World Order"
};

const char *romantic_words[] = {
    "love",
    "passion",
    "romance",
    "hearts",
    "desire",
    "kisses",
    "tender",
    "intimacy",
    "soulmate",
    "forever"
};

const char *conspiracy_keywords[] = {
    "secret",
    "hidden",
    "concealed",
    "elite",
    "shadowy",
    "powerful",
    "controlled",
    "orchestrated",
    "conspired",
    "manipulated"
};

void generate_conspiracy(char *conspiracy) {
    int i, j, random_index;
    strcpy(conspiracy, "");

    sprintf(conspiracy, "%s %s of the %s ",
        romance_random_word(romantic_words),
        conspiracy_random_word(conspiracy_themes),
        conspiracy_random_word(conspiracy_keywords));

    for (i = 0; i < 5; i++) {
        random_index = rand() % WORDS_COUNT;
        strcat(conspiracy, romance_random_word(romantic_words));
        strcat(conspiracy, " ");
        strcat(conspiracy, conspiracy_random_word(conspiracy_themes));
        strcat(conspiracy, " ");
        strcat(conspiracy, conspiracy_random_word(conspiracy_keywords));
        strcat(conspiracy, " ");
        if (i != 4) {
            strcat(conspiracy, "and ");
        }
    }

    strcat(conspiracy, ".");
}

void conspiracy_random_word(const char *arr[]) {
    int index = rand() % (sizeof(arr) / sizeof(arr[0]));
    return arr[index];
}

void romance_random_word(const char *arr[]) {
    int index = rand() % (sizeof(arr) / sizeof(arr[0]));
    return arr[index];
}

int main() {
    srand(time(NULL));
    char conspiracy[256];
    int i;

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(conspiracy);
        printf("Conspiracy %d: %s\n", i + 1, conspiracy);
    }

    return 0;
}