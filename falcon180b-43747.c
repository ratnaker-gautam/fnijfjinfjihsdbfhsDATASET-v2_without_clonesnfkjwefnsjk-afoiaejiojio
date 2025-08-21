//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 100
#define MAX_SENTENCE_SIZE 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    char sentence[MAX_SENTENCE_SIZE];
    int sentence_length;
    WordCount words[10];
    int num_words = 0;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_SIZE, stdin);
    sentence_length = strlen(sentence);

    // Split sentence into words
    char *token = strtok(sentence, " ");
    while (token!= NULL && num_words < 10) {
        strcpy(words[num_words].word, token);
        words[num_words].count = 1;
        num_words++;
        token = strtok(NULL, " ");
    }

    // Count occurrences of each word
    for (int i = 0; i < num_words; i++) {
        char *sentence_copy = strdup(sentence);
        char *word = strtok(sentence_copy, " ");
        while (word!= NULL) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
            }
            word = strtok(NULL, " ");
        }
        free(sentence_copy);
    }

    // Print word counts
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}