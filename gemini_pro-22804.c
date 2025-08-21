//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    // Create an array of words.
    Word words[MAX_WORDS];

    // Initialize the array of words.
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    // Read the words from the file.
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Could not open the file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH + 1];
    int index = 0;
    while (fgets(line, MAX_WORD_LENGTH + 1, file) != NULL) {
        // Remove the newline character from the line.
        line[strlen(line) - 1] = '\0';

        // Copy the line to the array of words.
        strcpy(words[index].word, line);

        // Increment the count of the word.
        words[index].count++;

        // Increment the index.
        index++;
    }

    // Close the file.
    fclose(file);

    // Check the spelling of the words in the input file.
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Could not open the file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, file) != NULL) {
        // Remove the newline character from the line.
        line[strlen(line) - 1] = '\0';

        // Check the spelling of the word.
        int found = 0;
        for (int i = 0; i < index; i++) {
            if (strcmp(words[i].word, line) == 0) {
                found = 1;
                break;
            }
        }

        // Print the word if it was not found.
        if (found == 0) {
            printf("%s\n", line);
        }
    }

    // Close the file.
    fclose(file);

    return 0;
}