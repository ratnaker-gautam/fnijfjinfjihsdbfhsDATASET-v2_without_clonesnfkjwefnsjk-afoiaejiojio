//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[1000];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        numWords = 0;

        // Convert sentence to lowercase
        for (i = 0; i < strlen(sentence); i++) {
            sentence[i] = tolower(sentence[i]);
        }

        // Tokenize sentence into words
        char *token = strtok(sentence, " ");

        while (token!= NULL) {
            // Remove punctuation from word
            if (isalpha(token[0])) {
                strcpy(word, token);
                word[strcspn(word, ".,?!;:\"'")] = '\0';
            } else {
                strcpy(word, token);
            }

            // Count occurrences of word
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            // Add new word to array
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " ");
        }

        // Sort words by frequency
        qsort(words, numWords, sizeof(WordCount), compareWords);

        // Print word frequency
        printf("Frequency of words in sentence:\n");

        for (i = 0; i < numWords; i++) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }

        printf("\n");
    }

    fclose(inputFile);

    return 0;
}