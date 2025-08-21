//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wc1 = a;
    const WordCount* wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE* fp;
    char line[256];
    char word[MAX_WORD_LEN];
    char temp[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read words from file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        i = 0;
        while ((word[i] = toupper(line[i]))!= '\0') {
            i++;
        }
        word[i] = '\0';

        // Check if word is already in array
        for (j = 0; j < numWords; j++) {
            if (strcmp(word, words[j].word) == 0) {
                // Word already exists, increment count
                words[j].count++;
                break;
            }
        }

        // Word not found in array, add it
        if (j == numWords) {
            strcpy(temp, word);
            strcpy(words[numWords].word, temp);
            words[numWords].count = 1;
            numWords++;
        }
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print results
    printf("Word frequency count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(fp);

    return 0;
}