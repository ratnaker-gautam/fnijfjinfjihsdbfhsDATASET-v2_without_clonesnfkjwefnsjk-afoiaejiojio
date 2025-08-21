//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char word[100];
    char translation[100];
} Vocabulary;

int main() {
    // Create an array of vocabulary words
    Vocabulary vocabulary[] = {
        {"hello", "salut"},
        {"world", "monde"},
        {"how", "comment"},
        {"are", "tu"}
    };

    // Define the function to translate words
    int translate(Vocabulary* vocabulary, char* word) {
        // Iterate through the vocabulary array
        for (int i = 0; i < sizeof(vocabulary) / sizeof(Vocabulary); i++) {
            // Compare the input word with each vocabulary word
            if (strcmp(vocabulary[i].word, word) == 0) {
                // If a match is found, return the translation
                return 0;
            }
        }

        // If no match is found, return -1
        return -1;
    }

    // Define the main program logic
    int main() {
        char word[100];
        printf("Enter a word: ");
        fgets(word, sizeof(word), stdin);

        // Remove the trailing newline character
        word[strcspn(word, "\n")] = '\0';

        // Translate the input word using the translate function
        int result = translate(vocabulary, word);

        if (result == 0) {
            printf("Translation: %s\n", vocabulary[result - 1].translation);
        } else {
            printf("Sorry, I don't understand that word.\n");
        }

        return 0;
    }
}