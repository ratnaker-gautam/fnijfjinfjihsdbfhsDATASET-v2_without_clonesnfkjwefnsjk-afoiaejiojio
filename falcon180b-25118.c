//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char line[100];
    char *word;
    Word words[MAX_WORDS];
    int numWords = 0;

    // Open the file
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Convert to lowercase and remove non-alphabetic characters
            char *p = word;
            while (*p!= '\0') {
                if (!isalpha(*p)) {
                    *p = '\0';
                }
                p++;
            }
            // Check if the word is already in the array
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            // If the word is not in the array, add it
            if (i == numWords) {
                if (numWords == MAX_WORDS) {
                    printf("Error: too many words.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Sort the array by word
    qsort(words, numWords, sizeof(Word), compareWords);

    // Print the results
    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}