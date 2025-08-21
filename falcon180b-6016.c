//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read the input file and count the frequency of each word
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            strcpy(word, token);
            int wordLength = strlen(word);
            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].frequency++;
                        break;
                    }
                }
                if (i == numWords) {
                    strcpy(words[numWords].word, word);
                    words[numWords].frequency = 1;
                    numWords++;
                    if (numWords == MAX_WORDS) {
                        printf("Maximum number of words reached.\n");
                        break;
                    }
                }
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Sort the words by frequency
    qsort(words, numWords, sizeof(Word), compareWords);

    // Print the word frequency
    printf("Word frequency:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    // Close the input file
    fclose(file);

    return 0;
}