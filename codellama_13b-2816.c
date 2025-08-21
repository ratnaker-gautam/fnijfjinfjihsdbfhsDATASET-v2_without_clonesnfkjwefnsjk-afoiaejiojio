//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: Linus Torvalds
/*
 * Linus Torvalds C Spell Checking Program
 *
 * This program takes a text file as input and performs a spell check on it.
 * It uses a dictionary of known words to check for spelling errors.
 *
 * Usage: ./spellcheck <filename>
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LEN 100

// dictionary of known words
const char *words[] = {
    "hello",
    "world",
    "how",
    "are",
    "you",
    "today",
    NULL
};

// check if a word is in the dictionary
int in_dict(const char *word) {
    for (int i = 0; words[i] != NULL; i++) {
        if (strcmp(word, words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// spell check a sentence
void spell_check(const char *sentence) {
    char *word = strtok(sentence, " ");
    while (word != NULL) {
        if (!in_dict(word)) {
            printf("Spelling error: '%s' is not in the dictionary.\n", word);
        }
        word = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: ./spellcheck <filename>\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    while (fgets(line, 1024, file) != NULL) {
        spell_check(line);
    }

    fclose(file);
    return 0;
}