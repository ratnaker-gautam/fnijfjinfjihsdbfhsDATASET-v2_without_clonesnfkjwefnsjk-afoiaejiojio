//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 30
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int count;
} WordFrequency;

int main() {
    FILE *dictionaryFile;
    char dictionaryFileName[50] = "dictionary.txt";
    char wordToCheck[MAX_WORD_LENGTH+1];
    char line[100];
    int i, j, k, wordLength, maxFrequency = 0, frequency;
    WordFrequency dictionary[MAX_DICTIONARY_SIZE];

    // Open the dictionary file
    dictionaryFile = fopen(dictionaryFileName, "r");

    if (dictionaryFile == NULL) {
        printf("Error: Dictionary file not found.\n");
        exit(1);
    }

    // Read the dictionary file
    i = 0;
    while (fgets(line, sizeof(line), dictionaryFile)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline character
        wordLength = strlen(line);

        // Check if the word is too long
        if (wordLength > MAX_WORD_LENGTH) {
            printf("Warning: Word '%s' is too long.\n", line);
            continue;
        }

        // Convert the word to lowercase
        for (j = 0; j < wordLength; j++) {
            line[j] = tolower(line[j]);
        }

        // Add the word to the dictionary
        strcpy(dictionary[i].word, line);
        dictionary[i].count = 0;
        i++;
    }

    fclose(dictionaryFile);

    // Get the word to check from the user
    printf("Enter a word to check: ");
    scanf("%s", wordToCheck);

    // Convert the word to lowercase
    for (j = 0; j < strlen(wordToCheck); j++) {
        wordToCheck[j] = tolower(wordToCheck[j]);
    }

    // Check if the word is in the dictionary
    for (i = 0; i < strlen(dictionary); i++) {
        k = 0;
        while (dictionary[i].word[k] == wordToCheck[k]) {
            k++;
            if (k == strlen(wordToCheck)) {
                printf("%s is a valid word.\n", wordToCheck);
                return 0;
            }
        }
    }

    // Check the frequency of the word
    frequency = 0;
    for (i = 0; i < strlen(dictionary); i++) {
        k = 0;
        while (dictionary[i].word[k] == wordToCheck[k]) {
            k++;
            if (k == strlen(wordToCheck)) {
                frequency = dictionary[i].count;
                break;
            }
        }
    }

    // Check if the word is a common misspelling
    if (frequency > 0) {
        printf("%s may be a common misspelling of %s.\n", wordToCheck, dictionary[frequency-1].word);
    } else {
        printf("%s is not a valid word.\n", wordToCheck);
    }

    return 0;
}