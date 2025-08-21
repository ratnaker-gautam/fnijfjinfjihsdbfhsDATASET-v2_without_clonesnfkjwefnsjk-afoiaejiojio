//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory conspiracies[MAX_CONSPIRACIES];

void generate_conspiracy_theory(int index) {
    int i, j, k;
    char word[MAX_WORD_LENGTH];
    char sentence[MAX_WORD_LENGTH * 10];
    char *punctuation = ".,!?;:";
    int num_words = rand() % MAX_WORDS + 1;

    for (i = 0; i < num_words; i++) {
        do {
            k = rand() % MAX_WORD_LENGTH;
        } while (k == 0);

        for (j = 0; j < k; j++) {
            word[j] = rand() % 26 + 'a';
        }

        word[k] = '\0';
        strcat(sentence, word);

        if (i < num_words - 1) {
            strcat(sentence, " ");
        }
    }

    strcat(sentence, punctuation[rand() % strlen(punctuation)]);
    strcat(sentence, " ");

    conspiracies[index].name = strdup(sentence);
    conspiracies[index].description = strdup("The theory that ");
    strcat(conspiracies[index].description, sentence);
}

int main(int argc, char *argv[]) {
    int i;
    srand(time(NULL));

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy_theory(i);
    }

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("Conspiracy Theory #%d:\n", i + 1);
        printf("Name: %s\n", conspiracies[i].name);
        printf("Description: %s\n\n", conspiracies[i].description);
    }

    return 0;
}