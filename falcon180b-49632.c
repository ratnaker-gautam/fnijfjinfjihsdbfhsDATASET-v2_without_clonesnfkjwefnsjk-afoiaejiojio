//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    char input[MAX_WORD_LEN];
    char sentence[MAX_WORD_LEN];
    WordCount words[MAX_SENTENCES];
    int numWords = 0;
    int i = 0;
    int j = 0;

    printf("Enter a sentence or phrase: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            input[i] = tolower(input[i]);
        }
    }

    // Split input into words
    char *token = strtok(input, " ");
    while (token!= NULL) {
        strcpy(sentence, token);

        // Remove punctuation and convert to lowercase
        for (i = 0; i < strlen(sentence); i++) {
            if (!isalpha(sentence[i])) {
                sentence[i] = '\0';
            } else {
                sentence[i] = tolower(sentence[i]);
            }
        }

        // Check if word is in array
        for (j = 0; j < numWords; j++) {
            if (strcmp(words[j].word, sentence) == 0) {
                words[j].count++;
                break;
            }
        }

        // Add new word to array
        if (j == numWords) {
            strcpy(words[numWords].word, sentence);
            words[numWords].count = 1;
            numWords++;
        }

        token = strtok(NULL, " ");
    }

    // Print word count
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}