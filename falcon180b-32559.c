//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 100

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
} ConspiracyTheory;

void generate_theory(ConspiracyTheory *theory) {
    static char *nouns[] = {"government", "aliens", "illuminati", "corporations", "secret societies"};
    static char *verbs[] = {"control", "manipulate", "hide", "conspire", "cover up"};
    static char *adjectives[] = {"sinister", "malevolent", "nefarious", "shadowy", "clandestine"};

    srand(time(NULL));

    theory->num_words = rand() % MAX_WORDS + 1;

    for (int i = 0; i < theory->num_words; i++) {
        int word_type = rand() % 3;

        switch (word_type) {
            case 0:
                theory->words[i] = adjectives[rand() % sizeof(adjectives) / sizeof(char *)];
                break;
            case 1:
                theory->words[i] = nouns[rand() % sizeof(nouns) / sizeof(char *)];
                break;
            case 2:
                theory->words[i] = verbs[rand() % sizeof(verbs) / sizeof(char *)];
                break;
        }
    }
}

void print_theory(ConspiracyTheory *theory) {
    printf("The %s %s is %s behind the scenes, ", theory->words[0], theory->words[1], theory->words[2]);

    for (int i = 3; i < theory->num_words; i++) {
        printf("%s ", theory->words[i]);
    }

    printf(". They don't want you to know the truth.\n");
}

int main() {
    ConspiracyTheory theory;

    generate_theory(&theory);
    print_theory(&theory);

    return 0;
}