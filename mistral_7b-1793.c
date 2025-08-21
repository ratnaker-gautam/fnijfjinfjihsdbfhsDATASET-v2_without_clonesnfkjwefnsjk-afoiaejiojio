//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ALIEN_WORD_LENGTH 50
#define MAX_HUMAN_WORD_LENGTH 50

// Alien language dictionary
const char *alien_words[] = {
    "qux", "quux", "quuxquux", "quuxquuxquux", "quuxquuxquuxquux"
};

// Human language dictionary
const char *human_words[] = {
    "apple", "banana", "cherry", "date", "elderberry"
};

// Alien to Human translation table
const char translations[][MAX_ALIEN_WORD_LENGTH][MAX_HUMAN_WORD_LENGTH] = {
    {"qux", "apple"},
    {"quux", "banana"},
    {"quuxquux", "cherry"},
    {"quuxquuxquux", "date"},
    {"quuxquuxquuxquux", "elderberry"}
};

int main() {
    char alien_input[MAX_ALIEN_WORD_LENGTH];
    char human_output[MAX_HUMAN_WORD_LENGTH];
    int i, j;

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter an alien word to translate:\n");

    fgets(alien_input, MAX_ALIEN_WORD_LENGTH, stdin);
    alien_input[strcspn(alien_input, "\n")] = '\0'; // Remove newline character

    for (i = 0; i < sizeof(alien_words) / sizeof(alien_words[0]); i++) {
        if (strcasecmp(alien_input, alien_words[i]) == 0) {
            strcpy(human_output, translations[i][0]);
            break;
        }
    }

    if (i == sizeof(alien_words) / sizeof(alien_words[0])) {
        printf("Sorry, we couldn't find a match for that alien word.\n");
    } else {
        for (j = 0; human_output[j] != '\0'; j++) {
            human_output[j] = toupper(human_output[j]);
        }
        printf("The human equivalent of %s is %s.\n", alien_input, human_output);
    }

    return 0;
}