//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 20
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *inputFile;
    char line[1024];
    char word[MAX_WORD_LEN];
    int wordCount = 0;
    WordCount *wordArray = NULL;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read words from input file
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int wordLen = strlen(token);
            if (wordLen > MAX_WORD_LEN) {
                wordLen = MAX_WORD_LEN;
            }
            strncpy(word, token, wordLen);
            word[wordLen] = '\0';

            // Convert word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Increment word count
            wordCount++;

            // Add word to array if not already present
            WordCount *newWord = (WordCount *)malloc(sizeof(WordCount));
            strncpy(newWord->word, word, MAX_WORD_LEN);
            newWord->count = 1;

            int index = wordCount - 1;
            while (index >= 0 && wordCount < MAX_WORD_COUNT) {
                if (strcmp(wordArray[index].word, word) == 0) {
                    wordArray[index].count++;
                    free(newWord);
                    break;
                }
                index--;
            }

            if (index == -1) {
                if (wordCount == MAX_WORD_COUNT) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                wordArray[wordCount] = *newWord;
                wordCount++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words alphabetically
    qsort(wordArray, wordCount, sizeof(WordCount), compareWords);

    // Print word frequency count
    printf("Word\tFrequency\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", wordArray[i].word, wordArray[i].count);
    }

    // Free memory
    for (int i = 0; i < wordCount; i++) {
        free(wordArray[i].word);
    }
    free(wordArray);

    fclose(inputFile);

    return 0;
}