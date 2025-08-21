//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACY_LENGTH 1000
#define MAX_WORD_LENGTH 20
#define MAX_WORDS 10
#define MAX_SENTENCES 5

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
} ConspiracyTheory;

void generate_conspiracy_theory(ConspiracyTheory *theory) {
    theory->num_words = rand() % MAX_WORDS + 1;
    for (int i = 0; i < theory->num_words; i++) {
        theory->words[i] = malloc(MAX_WORD_LENGTH * sizeof(char));
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        for (int j = 0; j < word_length; j++) {
            theory->words[i][j] = rand() % 26 + 'a';
        }
        theory->words[i][word_length] = '\0';
    }
}

void generate_sentences(ConspiracyTheory *theory, int num_sentences) {
    for (int i = 0; i < num_sentences; i++) {
        int sentence_length = rand() % MAX_SENTENCES + 1;
        char sentence[MAX_CONSPIRACY_LENGTH];
        strcpy(sentence, theory->words[rand() % theory->num_words]);
        for (int j = 1; j < sentence_length; j++) {
            int word_index = rand() % theory->num_words;
            strcat(sentence, " ");
            strcat(sentence, theory->words[word_index]);
        }
        strcat(sentence, ".");
        printf("%s\n", sentence);
    }
}

int main() {
    srand(time(NULL));
    ConspiracyTheory theory;
    generate_conspiracy_theory(&theory);
    printf("Conspiracy Theory:\n");
    generate_sentences(&theory, MAX_SENTENCES);
    return 0;
}