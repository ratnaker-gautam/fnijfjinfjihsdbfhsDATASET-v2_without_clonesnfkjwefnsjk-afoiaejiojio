//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define NUM_WORDS 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[NUM_WORDS] = {{"", 0}};
    int numWords = 0;

    // Open the log file
    fp = fopen("log.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    // Read the log file and count the words
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (numWords < NUM_WORDS - 1) {
                strcpy(wordCounts[numWords].word, token);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print the word counts
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Close the log file
    fclose(fp);

    return 0;
}