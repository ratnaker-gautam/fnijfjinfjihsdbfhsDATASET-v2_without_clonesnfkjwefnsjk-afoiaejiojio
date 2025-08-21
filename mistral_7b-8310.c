//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define NUM_OF_WORDS 10000

typedef struct Word {
    char word[MAX_WORD_LENGTH + 1];
    int isValid;
} Word;

Word dictionary[NUM_OF_WORDS];

void loadDictionary() {
    FILE *file;
    char fileName[] = "dictionary.txt";
    char line[MAX_WORD_LENGTH + 1];
    int i = 0;

    file = fopen(fileName, "r");

    if (file == NULL) {
        printf("Error: Could not open dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        strcpy(dictionary[i].word, line);
        dictionary[i].isValid = 1;
        i++;
    }

    fclose(file);
}

int isValidWord(char *word) {
    int i;

    for (i = 0; i < NUM_OF_WORDS; i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            return dictionary[i].isValid;
        }
    }

    return 0;
}

void checkWord(char *word) {
    int isValid;

    isValid = isValidWord(word);

    if (isValid) {
        printf("%s is a valid word.\n", word);
    } else {
        printf("%s is not a valid word.\n", word);
    }
}

int main() {
    char inputWord[MAX_WORD_LENGTH + 1];

    loadDictionary();

    printf("Enter words to check their validity (type 'exit' to quit):\n");

    while (1) {
        fgets(inputWord, sizeof(inputWord), stdin);
        inputWord[strcspn(inputWord, "\n")] = '\0'; // remove newline character

        if (strcmp(inputWord, "exit") == 0) {
            break;
        }

        checkWord(inputWord);
    }

    return 0;
}