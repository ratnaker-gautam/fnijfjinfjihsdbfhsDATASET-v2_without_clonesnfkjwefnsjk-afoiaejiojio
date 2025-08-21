//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char ch;
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int i, j;

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Open input file
    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    // Read file and count words
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            j = 1;
            while ((ch = fgetc(fp))!= EOF && isalpha(ch)) {
                word[j++] = tolower(ch);
            }
            word[j] = '\0';

            // Increment word count
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
        }
    }

    // Close input file
    fclose(fp);

    // Print word counts
    printf("Word Counts:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}