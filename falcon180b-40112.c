//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Structure to hold words and their translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} WordPair;

int main() {
    // Initialize the dictionary with some words
    WordPair dictionary[] = {
        {"hello", "kjhg"},
        {"world", "lkjh"},
        {"apple", "qwerty"},
        {"banana", "asdfg"},
        {"cherry", "zxcvb"}
    };

    int numWords = sizeof(dictionary) / sizeof(dictionary[0]);

    // Prompt the user for a sentence to translate
    char sentence[MAX_WORD_LENGTH * 10];
    printf("Enter a sentence to translate: ");
    fgets(sentence, sizeof(sentence), stdin);

    // Tokenize the sentence into words
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        // Look up the word in the dictionary
        WordPair *pair = NULL;
        for (int i = 0; i < numWords; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                pair = &dictionary[i];
                break;
            }
        }

        // If the word is not in the dictionary, use a placeholder
        if (pair == NULL) {
            pair = &dictionary[numWords];
            strcpy(pair->english, token);
            strcpy(pair->alien, "unknown");
        }

        // Print the translation
        printf("%s -> %s\n", token, pair->alien);

        // Get the next word
        token = strtok(NULL, " ");
    }

    return 0;
}