//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_sentence(char *sentence) {
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';
}

void tokenize_sentence(char *sentence, char **tokens) {
    int num_tokens = 0;
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_frequencies(WordFrequency *frequencies, int num_frequencies) {
    qsort(frequencies, num_frequencies, sizeof(WordFrequency), compare_words);
    for (int i = 0; i < num_frequencies; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    read_sentence(sentence);

    char *tokens[MAX_SENTENCE_LENGTH / MAX_WORD_LENGTH];
    int num_tokens = 0;
    tokenize_sentence(sentence, tokens);

    WordFrequency frequencies[MAX_SENTENCE_LENGTH / MAX_WORD_LENGTH];
    memset(frequencies, 0, sizeof(frequencies));

    for (int i = 0; i < num_tokens; i++) {
        char *token = tokens[i];
        int token_length = strlen(token);
        if (token_length > MAX_WORD_LENGTH - 1) {
            token_length = MAX_WORD_LENGTH - 1;
        }
        strncpy(frequencies[i].word, token, token_length);
        frequencies[i].count++;
    }

    print_word_frequencies(frequencies, num_tokens);

    return 0;
}