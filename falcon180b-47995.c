//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char text[10000];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    // Read in the text
    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    // Tokenize the text
    token = strtok(text, ",.?!:;\"'");
    while (token!= NULL) {
        // Check if the word is already in the list
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        // If the word is not in the list, add it
        if (i == numWords) {
            strncpy(words[numWords].word, token, MAX_WORD_LENGTH);
            words[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
            words[numWords].count = 1;
            numWords++;
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many words!\n");
                exit(1);
            }
        }
        token = strtok(NULL, ",.?!:;\"'");
    }

    // Sort the words by count
    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the word counts
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}