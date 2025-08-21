//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_NUM_WORDS 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_sentence(char sentence[MAX_SENTENCE_LENGTH]) {
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';
}

void tokenize_sentence(char sentence[MAX_SENTENCE_LENGTH], char words[MAX_NUM_WORDS][MAX_WORD_LENGTH]) {
    char *token = strtok(sentence, " ");
    int num_words = 0;

    while (token!= NULL && num_words < MAX_NUM_WORDS) {
        strcpy(words[num_words], token);
        num_words++;
        token = strtok(NULL, " ");
    }
}

void count_word_frequencies(char words[MAX_NUM_WORDS][MAX_WORD_LENGTH], int num_words, WordFrequency frequencies[MAX_NUM_WORDS]) {
    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < i; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequencies[i].count = frequencies[j].count;
                break;
            }
        }
    }
}

void print_word_frequencies(WordFrequency frequencies[MAX_NUM_WORDS], int num_words) {
    printf("Word frequencies:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_NUM_WORDS][MAX_WORD_LENGTH];
    WordFrequency frequencies[MAX_NUM_WORDS];

    read_sentence(sentence);
    tokenize_sentence(sentence, words);
    count_word_frequencies(words, strlen(sentence), frequencies);
    print_word_frequencies(frequencies, strlen(sentence));

    return 0;
}