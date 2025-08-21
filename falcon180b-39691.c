//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    FILE *fp;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file\n");
        exit(1);
    }

    // Read input file
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        char *token = strtok(line, ",.?!:;\"'()[]{}<>");
        while (token!= NULL) {
            // Check if word is already in array
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add new word to array if not found
            if (!found) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!:;\"'()[]{}<>");
        }
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word frequency table
    printf("Word Frequency Table:\n");
    printf("----------------------\n");
    printf("Word\t\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%-20s\t%d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(fp);

    return 0;
}