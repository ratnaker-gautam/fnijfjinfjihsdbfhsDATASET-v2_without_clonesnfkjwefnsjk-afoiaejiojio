//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Donald Knuth
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[10000];
    char word[MAX_WORD_LENGTH];
    char *token;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter a passage of text:\n");
    fgets(input, sizeof(input), stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input
    token = strtok(input, ",.!?;:\"'");
    while (token!= NULL) {
        // Convert to lowercase and remove punctuation
        for (i = 0; i < strlen(token); i++) {
            if (!isalpha(token[i])) {
                token[i] = '\0';
            } else {
                token[i] = tolower(token[i]);
            }
        }

        // Check if word is already in array
        int found = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // Add new word to array
        if (!found) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
        }

        token = strtok(NULL, ",.!?;:\"'");
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}