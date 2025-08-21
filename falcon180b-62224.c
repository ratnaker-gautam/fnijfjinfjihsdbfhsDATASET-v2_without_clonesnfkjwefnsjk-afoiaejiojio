//Falcon-180B DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    struct Word words[MAX_WORDS];
    int numWords = 0;
    int i = 0;
    int j = 0;
    int k = 0;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read input file and count words
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isspace(line[i])) {
                line[i] = '\0';
            }
        }
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, line);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    // Sort words alphabetically
    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                strcpy(words[i].word, words[j].word);
                words[i].count = words[j].count;
                strcpy(words[j].word, words[i].word);
                words[j].count = words[i].count;
            }
        }
    }

    // Print word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}