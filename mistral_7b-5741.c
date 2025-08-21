//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 10
#define WORDS_COUNT 5

typedef struct {
    char word[WORDS_COUNT][15];
} theory;

theory conspiracies[MAX_THEORIES];

void generate_conspiracy(theory *conspiracy) {
    int i;
    char *alien_terms[] = {"Zetas", "Grey", "Reptilians"};
    char *government_agencies[] = {"CIA", "FBI", "NSA"};
    char *events[] = {"moon landing", "9/11", "JFK assassination"};

    for (i = 0; i < WORDS_COUNT; i++) {
        if (i == 0) {
            strcpy(conspiracy->word[i], "In the post-apocalyptic wasteland");
            continue;
        }

        switch (rand() % 3) {
            case 0:
                strcpy(conspiracy->word[i], alien_terms[rand() % 3]);
                break;
            case 1:
                strcpy(conspiracy->word[i], government_agencies[rand() % 3]);
                break;
            case 2:
                strcpy(conspiracy->word[i], events[rand() % 3]);
                break;
        }

        strcat(conspiracy->word[i], " ");
    }

    strcat(conspiracy->word[0], "conspired to ");

    for (i = 1; i < WORDS_COUNT; i++) {
        if (i == WORDS_COUNT - 1) {
            strcat(conspiracy->word[0], conspiracies[rand() % MAX_THEORIES].word[i]);
            strcat(conspiracy->word[0], " manipulate the ");
        } else {
            strcat(conspiracy->word[0], conspiracies[rand() % MAX_THEORIES].word[i]);
            strcat(conspiracy->word[0], " ");
        }
    }

    strcat(conspiracy->word[0], "survivors, creating a new world order!");
}

int main() {
    int i;
    theory random_conspiracy;

    srand(time(NULL));

    for (i = 0; i < MAX_THEORIES; i++) {
        generate_conspiracy(&conspiracies[i]);
    }

    generate_conspiracy(&random_conspiracy);

    printf("Random Conspiracy Theory:\n%s\n", random_conspiracy.word[0]);

    return 0;
}