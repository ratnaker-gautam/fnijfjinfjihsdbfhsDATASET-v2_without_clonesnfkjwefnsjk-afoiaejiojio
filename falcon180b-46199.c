//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    int i, j, k;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Open the input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read the input file line by line
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        j = 0;
        k = 0;
        while (k < strlen(line)) {
            if (isspace(line[k])) {
                // Found end of word
                line[k] = '\0';
                strcpy(word, &line[j]);
                j = k + 1;

                // Check if word already exists in the word count array
                for (i = 0; i < numWords; i++) {
                    if (strcmp(word, words[i].word) == 0) {
                        // Word already exists, increment count
                        words[i].count++;
                        break;
                    }
                }

                // Word does not exist, add it to the array
                if (i == numWords) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            } else {
                // Still in word, keep going
                k++;
            }
        }
    }

    // Close the input file
    fclose(fp);

    // Print the word counts
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}