//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

// Structure to store words and their translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Word;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Load the dictionary
    FILE *dictFile = fopen("dictionary.txt", "r");
    if (dictFile == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    Word words[MAX_WORDS];
    int numWords = 0;

    // Read words from the dictionary file
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, dictFile)!= NULL) {
        char *token = strtok(line, " ");
        if (token == NULL)
            continue;

        char *english = token;
        char *alien = strtok(NULL, " ");

        if (alien == NULL) {
            printf("Error: missing translation for word '%s'.\n", english);
            continue;
        }

        strcpy(words[numWords].english, english);
        strcpy(words[numWords].alien, alien);
        numWords++;
    }

    fclose(dictFile);

    // Translate a sentence
    char sentence[MAX_WORD_LENGTH];
    printf("Enter a sentence to translate: ");
    fgets(sentence, MAX_WORD_LENGTH, stdin);

    // Tokenize the sentence
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        // Look up the word in the dictionary
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, words[i].english) == 0) {
                // Found a match, print the translation
                printf("%s ", words[i].alien);
                break;
            }
        }

        // If no match was found, print an error message
        if (i == numWords) {
            printf("Error: unknown word '%s'.\n", token);
        }

        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}