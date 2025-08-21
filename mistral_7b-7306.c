//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_KEYWORDS 10
#define WORD_LENGTH 20

char *keywords[NUM_KEYWORDS] = {
    "New World Order",
    "Illuminati",
    "Reptilian",
    "Moon Landing Hoax",
    "9/11 Inside Job",
    "Chemtrails",
    "Flat Earth",
    "Alien Invasion",
    "Bilderberg Group",
    "Masonic Plot"
};

void generate_conspiracy_theory(void) {
    int i, j;
    char theory[100];
    char keyword[WORD_LENGTH];
    char *current_keyword;

    srand(time(NULL));

    strcpy(theory, "Have you heard about the ");

    i = rand() % NUM_KEYWORDS;
    current_keyword = keywords[i];

    strncpy(keyword, current_keyword, WORD_LENGTH);
    strcat(theory, keyword);
    strcat(theory, " conspiracy? ");

    j = rand() % 3;

    switch (j) {
        case 0:
            strcat(theory, "They control the weather with HAARP! ");
            break;
        case 1:
            strcat(theory, "The truth is hidden in plain sight! ");
            break;
        case 2:
            strcat(theory, "It's all a government cover-up! ");
            break;
    }

    printf("%s\n", theory);
}

int main() {
    int i;

    for (i = 0; i < 5; i++) {
        generate_conspiracy_theory();
    }

    return 0;
}