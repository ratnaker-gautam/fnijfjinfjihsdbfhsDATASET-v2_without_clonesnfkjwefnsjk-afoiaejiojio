//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 200

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int numWords = 0;
    int i;
    WordFrequency words[MAX_WORDS];

    srand(time(NULL));

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read sentences from file
    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        // Tokenize sentence into words
        char *token = strtok(sentence, " \t\r\n\f\v");
        while (token!= NULL) {
            // Convert word to lowercase
            for (i = 0; i < strlen(token); i++) {
                if (isalpha(token[i])) {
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
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;

                if (numWords >= MAX_WORDS) {
                    printf("Error: maximum number of words exceeded.\n");
                    exit(1);
                }
            }

            token = strtok(NULL, " \t\r\n\f\v");
        }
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