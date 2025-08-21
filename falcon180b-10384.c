//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 1000

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
} ConspiracyTheory;

ConspiracyTheory generate_theory(void) {
    ConspiracyTheory theory = {0};
    const char *nouns[] = {"aliens", "government", "corporations", "illuminati", "lizard people", "secret societies"};
    const char *verbs[] = {"control", "manipulate", "cover up", "suppress", "hide", "conspire"};
    const char *adjectives[] = {"sinister", "shadowy", "malevolent", "nefarious", "devious", "evil"};
    const char *prepositions[] = {"behind", "in", "with", "through", "using", "by"};

    srand(time(NULL));
    int num_words = rand() % MAX_WORDS + 1;

    for (int i = 0; i < num_words; i++) {
        int word_type = rand() % 6;
        switch (word_type) {
            case 0:
                theory.words[i] = nouns[rand() % sizeof(nouns) / sizeof(nouns[0])];
                break;
            case 1:
                theory.words[i] = verbs[rand() % sizeof(verbs) / sizeof(verbs[0])];
                break;
            case 2:
                theory.words[i] = adjectives[rand() % sizeof(adjectives) / sizeof(adjectives[0])];
                break;
            case 3:
                theory.words[i] = prepositions[rand() % sizeof(prepositions) / sizeof(prepositions[0])];
                break;
            default:
                theory.words[i] = nouns[rand() % sizeof(nouns) / sizeof(nouns[0])];
                break;
        }
    }

    theory.num_words = num_words;
    return theory;
}

void print_theory(const ConspiracyTheory *theory) {
    for (int i = 0; i < theory->num_words; i++) {
        printf("%s ", theory->words[i]);
    }
    printf("\n");
}

int main(void) {
    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        ConspiracyTheory theory = generate_theory();
        print_theory(&theory);
    }

    return 0;
}