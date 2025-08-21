//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char ch;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int i, j;
    WordCount words[MAX_WORDS];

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

    // Read input file and count word occurrences
    while (fgets(line, sizeof(line), fp)!= NULL) {
        i = 0;
        while ((ch = tolower(line[i]))!= '\0') {
            if (isalpha(ch)) {
                // Check if word already exists in array
                j = 0;
                while (j < MAX_WORDS && words[j].count > 0) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].count++;
                        break;
                    }
                    j++;
                }
                // Add new word to array
                if (j == MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded\n");
                    exit(1);
                }
                strcpy(words[j].word, word);
                words[j].count = 1;
            }
            i++;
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