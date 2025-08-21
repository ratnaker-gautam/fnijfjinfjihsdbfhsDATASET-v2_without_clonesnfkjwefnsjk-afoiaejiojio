//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct ConspiracyTheory {
    char name[MAX_WORD_LENGTH];
    char subject[MAX_WORD_LENGTH];
    char verb[MAX_WORD_LENGTH];
    char object[MAX_WORD_LENGTH];
};

void generate_conspiracy_theory(struct ConspiracyTheory* theory) {
    srand(time(NULL));

    int num_words = rand() % MAX_WORDS + 1;
    int i;

    for (i = 0; i < num_words; i++) {
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH];

        int j;
        for (j = 0; j < word_length; j++) {
            word[j] = rand() % 26 + 'a';
        }

        int word_type = rand() % 4;

        switch (word_type) {
            case 0:
                strcpy(theory->name, word);
                break;
            case 1:
                strcpy(theory->subject, word);
                break;
            case 2:
                strcpy(theory->verb, word);
                break;
            case 3:
                strcpy(theory->object, word);
                break;
        }
    }

    int theory_type = rand() % 3;

    switch (theory_type) {
        case 0:
            sprintf(theory->name, "The %s Agenda", theory->subject);
            break;
        case 1:
            sprintf(theory->name, "%s's %s Conspiracy", theory->subject, theory->verb);
            break;
        case 2:
            sprintf(theory->name, "The %s %s", theory->verb, theory->object);
            break;
    }
}

int main() {
    struct ConspiracyTheory theories[MAX_CONSPIRACIES];

    int i;
    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy_theory(&theories[i]);
        printf("%s\n", theories[i].name);
    }

    return 0;
}