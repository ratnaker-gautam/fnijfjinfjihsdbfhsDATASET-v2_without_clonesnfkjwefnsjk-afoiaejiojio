//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void process_sentence(char* sentence, WordFrequency* word_frequencies) {
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (isalpha(token[i])) {
                token[i] = tolower(token[i]);
            } else {
                token[i] = '\0';
                break;
            }
        }
        int word_length = strlen(token);
        if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
            int j;
            for (j = 0; j < MAX_WORDS; j++) {
                if (strcmp(word_frequencies[j].word, token) == 0) {
                    word_frequencies[j].count++;
                    break;
                }
            }
            if (j == MAX_WORDS) {
                strcpy(word_frequencies[j].word, token);
                word_frequencies[j].count = 1;
            }
        }
        token = strtok(NULL, " ");
    }
}

void print_word_frequencies(WordFrequency* word_frequencies) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_frequencies[i].count > 0) {
            printf("%s\t%d\n", word_frequencies[i].word, word_frequencies[i].count);
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    WordFrequency word_frequencies[MAX_WORDS];
    memset(word_frequencies, 0, sizeof(word_frequencies));

    process_sentence(sentence, word_frequencies);

    print_word_frequencies(word_frequencies);

    return 0;
}