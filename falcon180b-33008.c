//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    char sentence[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, k, n;
    WordFrequency words[MAX_WORDS];

    // Initialize all word frequencies to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Read input sentence
    printf("Enter a sentence: ");
    fgets(sentence, MAX_WORD_LENGTH, stdin);

    // Convert sentence to lowercase
    for (i = 0; i < strlen(sentence); i++) {
        if (isalpha(sentence[i])) {
            sentence[i] = tolower(sentence[i]);
        }
    }

    // Tokenize sentence into words
    j = 0;
    k = 0;
    while (j < strlen(sentence)) {
        if (isalpha(sentence[j])) {
            word[k] = sentence[j];
            k++;
        } else {
            word[k] = '\0';
            k = 0;
            j++;
        }
    }
    word[k] = '\0';

    // Count word frequencies
    for (i = 0; i < strlen(sentence); i++) {
        if (isalpha(sentence[i])) {
            n = 0;
            while (n < MAX_WORDS && strcmp(words[n].word, word)!= 0) {
                n++;
            }
            if (n == MAX_WORDS) {
                printf("Too many unique words in sentence.\n");
                return 1;
            }
            words[n].count++;
        }
    }

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}