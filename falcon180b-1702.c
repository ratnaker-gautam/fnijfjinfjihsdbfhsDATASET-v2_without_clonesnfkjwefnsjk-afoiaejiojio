//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    char input[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    printf("Enter a sentence: ");
    fgets(input, MAX_WORD_LEN, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Tokenize the input
    char *token = strtok(input, " ");
    while (token!= NULL) {
        // Convert token to lowercase
        strcpy(word, token);
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        // Check if word is already in the array
        int found = 0;
        for (int i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If word is not found, add it to the array
        if (!found) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }

        token = strtok(NULL, " ");
    }

    // Sort the array by word count
    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the results
    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}