//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_NAMES 50
#define MAX_VERBS 50
#define MAX_NOUNS 50
#define MAX_ADVERBS 50
#define MAX_ADJECTIVES 50

typedef struct {
    char *name;
    char *verb;
    char *noun;
    char *adverb;
    char *adjective;
} ConspiracyTheory;

ConspiracyTheory generate_conspiracy_theory() {
    ConspiracyTheory theory;
    theory.name = (char *)malloc(MAX_NAMES * sizeof(char));
    theory.verb = (char *)malloc(MAX_VERBS * sizeof(char));
    theory.noun = (char *)malloc(MAX_NOUNS * sizeof(char));
    theory.adverb = (char *)malloc(MAX_ADVERBS * sizeof(char));
    theory.adjective = (char *)malloc(MAX_ADJECTIVES * sizeof(char));

    srand(time(NULL));

    // Fill in the blanks with random words
    for (int i = 0; i < strlen(theory.name = "The _______ _______"); i++) {
        theory.name[i] = (char)(rand() % 26 + 'a');
    }
    for (int i = 0; i < strlen(theory.verb = "are _________"); i++) {
        theory.verb[i] = (char)(rand() % 26 + 'a');
    }
    for (int i = 0; i < strlen(theory.noun = "the ________"); i++) {
        theory.noun[i] = (char)(rand() % 26 + 'a');
    }
    for (int i = 0; i < strlen(theory.adverb = "in a ________ manner"); i++) {
        theory.adverb[i] = (char)(rand() % 26 + 'a');
    }
    for (int i = 0; i < strlen(theory.adjective = "and it's all part of a ________ plan"); i++) {
        theory.adjective[i] = (char)(rand() % 26 + 'a');
    }

    return theory;
}

void print_conspiracy_theory(ConspiracyTheory theory) {
    printf("The %s are %s the %s in a %s manner, and it's all part of a %s plan.\n", theory.name, theory.verb, theory.noun, theory.adverb, theory.adjective);
}

int main() {
    ConspiracyTheory theory = generate_conspiracy_theory();
    print_conspiracy_theory(theory);

    return 0;
}