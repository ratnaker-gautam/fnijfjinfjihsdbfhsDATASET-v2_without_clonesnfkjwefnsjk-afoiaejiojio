//Falcon-180B DATASET v1.0 Category: Text processing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    char input[MAX_WORDS];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter some text: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input into individual words
    token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        words[numWords].word = strdup(token);
        words[numWords].count = 1;
        numWords++;
        token = strtok(NULL, ",.?!;:");
    }

    // Count frequency of each word
    for (i = 0; i < numWords; i++) {
        int j;
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count += words[j].count;
                words[j].count = 0;
            }
        }
    }

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}