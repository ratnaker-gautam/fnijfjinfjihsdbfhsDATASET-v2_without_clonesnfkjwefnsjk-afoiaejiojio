//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define NUM_FORTUNES 50

struct fortune {
    char text[MAX_LENGTH];
    int length;
};

void generate_random_fortune(struct fortune *fortune) {
    const char *adjectives[] = {"amazing", "incredible", "astonishing", "mind-blowing", "unbelievable", "remarkable", "phenomenal", "extraordinary", "outstanding", "spectacular"};
    const char *nouns[] = {"future", "life", "destiny", "journey", "path", "dreams", "goals", "ambitions", "success", "happiness"};
    const char *verbs[] = {"awaits", "holds", "promises", "guarantees", "ensures", "offers", "provides", "delivers", "brings", "creates"};

    srand(time(NULL));
    int adjective_index = rand() % sizeof(adjectives) / sizeof(adjectives[0]);
    int noun_index = rand() % sizeof(nouns) / sizeof(nouns[0]);
    int verb_index = rand() % sizeof(verbs) / sizeof(verbs[0]);

    strcpy(fortune->text, adjectives[adjective_index]);
    strcat(fortune->text, " ");
    strcat(fortune->text, nouns[noun_index]);
    strcat(fortune->text, " ");
    strcat(fortune->text, verbs[verb_index]);
    strcat(fortune->text, ".");

    fortune->length = strlen(fortune->text);
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];

    for (int i = 0; i < NUM_FORTUNES; i++) {
        generate_random_fortune(&fortunes[i]);
    }

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int fortune_index = rand() % NUM_FORTUNES;
            printf("%s\n", fortunes[fortune_index].text);
        }
    } while (choice!= 2);

    return 0;
}