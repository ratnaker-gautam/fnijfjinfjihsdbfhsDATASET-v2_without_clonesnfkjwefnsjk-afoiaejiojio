//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    char input[100000];
    char word[MAX_WORD_LENGTH];
    struct Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Read input from user
    printf("Enter text: ");
    fgets(input, sizeof(input), stdin);

    // Tokenize input into words
    char *token = strtok(input, " \t\r\n\f\v,.?!;:");
    while (token!= NULL) {
        // Convert word to lowercase
        int j = 0;
        while (isalnum(token[j]) && j < MAX_WORD_LENGTH - 1) {
            word[j] = tolower(token[j]);
            j++;
        }
        word[j] = '\0';

        // Check if word already exists in words array
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, word) == 0) {
                // Word already exists, increment count
                words[i].count++;
                break;
            }
        }

        // If word does not already exist, add it to array
        if (i == numWords) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }

        // Get next token
        token = strtok(NULL, " \t\r\n\f\v,.?!;:");
    }

    // Print word counts
    printf("Word counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}