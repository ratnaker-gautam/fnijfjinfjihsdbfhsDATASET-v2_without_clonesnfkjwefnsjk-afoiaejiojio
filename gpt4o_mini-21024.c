//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICT_SIZE 10000

// Function prototypes
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);
int checkSpelling(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictCount);
void toLowercase(char *str);

int main() {
    char dictionary[DICT_SIZE][MAX_WORD_LENGTH];
    int dictCount = loadDictionary("dictionary.txt", dictionary);
    if (dictCount < 0) {
        fprintf(stderr, "Failed to load dictionary.\n");
        return 1;
    }

    char input[MAX_WORD_LENGTH];
    printf("Enter text (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *token = strtok(input, " ");
        while (token != NULL) {
            char word[MAX_WORD_LENGTH];
            strncpy(word, token, MAX_WORD_LENGTH);
            word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
            toLowercase(word);

            if (checkSpelling(word, dictionary, dictCount)) {
                printf("Correct: %s\n", token);
            } else {
                printf("Incorrect: %s\n", token);
            }
            token = strtok(NULL, " ");
        }
    }

    return 0;
}

int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1; // Could not open file
    }

    int count = 0;
    while (count < DICT_SIZE && fscanf(file, "%99s", dictionary[count]) == 1) {
        count++;
    }

    fclose(file);
    return count; // Return the number of words loaded
}

int checkSpelling(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictCount) {
    for (int i = 0; i < dictCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found in dictionary
        }
    }
    return 0; // Word not found
}

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}