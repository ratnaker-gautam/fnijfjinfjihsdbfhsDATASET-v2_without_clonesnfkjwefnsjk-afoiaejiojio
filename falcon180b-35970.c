//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 100000

typedef struct {
    char word[100];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[100];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i = 0;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read input file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert line to lowercase
        for (int j = 0; j < strlen(line); j++) {
            line[j] = tolower(line[j]);
        }

        // Tokenize line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            // Check if word is already in array
            int found = 0;
            for (int k = 0; k < numWords; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                // Add new word to array
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words (%d) exceeded.\n", MAX_WORDS);
                    exit(1);
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " ");
        }
    }

    // Sort array by word
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(file);
    return 0;
}