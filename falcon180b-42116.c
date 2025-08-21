//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct conspiracy_theory {
    char name[MAX_WORD_LENGTH];
    char details[MAX_WORD_LENGTH * 10];
};

void generate_conspiracy_theory(struct conspiracy_theory* theory) {
    srand(time(NULL));
    int num_words = rand() % MAX_WORDS + 1;

    for (int i = 0; i < num_words; i++) {
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < word_length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[word_length] = '\0';

        strcat(theory->name, word);
        strcat(theory->name, " ");

        strcat(theory->details, word);
        strcat(theory->details, " ");
    }

    theory->details[strlen(theory->details) - 1] = '\0';
}

int main() {
    struct conspiracy_theory theories[MAX_CONSPIRACIES];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy_theory(&theories[i]);
    }

    printf("Random Conspiracy Theories:\n");
    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("%s: %s\n", theories[i].name, theories[i].details);
    }

    return 0;
}