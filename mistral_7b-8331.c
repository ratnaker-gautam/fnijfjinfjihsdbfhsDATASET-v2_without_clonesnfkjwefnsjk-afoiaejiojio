//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define WORD_SIZE 50

typedef struct Word {
    char word[WORD_SIZE];
    int count;
} Word;

void process_line(char line[], Word words[]) {
    int i = 0;
    char word[WORD_SIZE];
    int length = 0;

    while (isspace(line[i])) i++; // Skip leading spaces

    if (line[i] == '\0') return; // Empty line

    while (length + 1 < WORD_SIZE && isalnum(line[i])) {
        word[length] = tolower(line[i]);
        length++;
        i++;
    }

    word[length] = '\0'; // Null terminate the word

    for (int j = 0; j < 10; j++) { // Check for existing word
        if (strcmp(words[j].word, word) == 0) {
            words[j].count++;
            return;
        }
    }

    // Word not found, add it to the array
    Word new_word = {word, 1};
    for (int j = 0; j < 10; j++) {
        if (strcmp(words[j].word, "\0") == 0) {
            words[j] = new_word;
            break;
        }
    }
}

int main() {
    char line[BUFFER_SIZE];
    Word words[10];

    for (int i = 0; i < 10; i++) words[i].count = 0;

    while (fgets(line, BUFFER_SIZE, stdin) != NULL) {
        process_line(line, words);
    }

    printf("\nWord count:\n");

    for (int i = 0; i < 10 && strlen(words[i].word) > 0; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}