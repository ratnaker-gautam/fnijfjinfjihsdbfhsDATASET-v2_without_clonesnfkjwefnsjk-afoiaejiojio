//Falcon-180B DATASET v1.0 Category: Text processing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    char input[MAX_WORD_LEN];
    char *token;
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LEN, stdin);

    // Convert input string to lowercase
    for (int i = 0; i < strlen(input); i++) {
        input[i] = tolower(input[i]);
    }

    // Tokenize input string
    token = strtok(input, " ");
    while (token!= NULL) {
        if (wordCount < MAX_WORDS) {
            strcpy(words[wordCount].word, token);
            words[wordCount].count = 1;
            wordCount++;
        } else {
            printf("Max word limit reached.\n");
            break;
        }
        token = strtok(NULL, " ");
    }

    // Sort words by frequency
    int temp;
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (words[j].count > words[i].count) {
                temp = words[i].count;
                words[i].count = words[j].count;
                words[j].count = temp;
            }
        }
    }

    // Print word count and frequency
    printf("\nWord count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}