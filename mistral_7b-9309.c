//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIEN_ABC "XqwErvTgYlZsDhPqOmbNkCjF!"

typedef struct {
    char original[50];
    char alien[50];
} Translation;

void translate_single_char(char c, char *alien_out) {
    int index;

    for (index = 0; ALIEN_ABC[index] != '\0'; index++) {
        if (c == ALIEN_ABC[index]) {
            *alien_out = index + 'A';
            return;
        }
    }

    printf("Error: Unknown character %c encountered!\n", c);
    exit(1);
}

void translate_string(char *original, char *alien) {
    int i;
    Translation translation_table[strlen(original)];

    for (i = 0; i < strlen(original); i++) {
        char alien_char;

        translate_single_char(original[i], &alien_char);
        translation_table[i].original[i] = original[i];
        translation_table[i].alien[i] = alien_char;
    }

    strcpy(alien, "");

    for (i = 0; i < strlen(original); i++) {
        alien[i] = translation_table[i].alien[0];
    }

    printf("Original: %s\n", original);
    printf("Alien: %s\n", alien);
}

int main() {
    char original[100], alien[100];

    printf("Enter English sentence: ");
    fgets(original, sizeof(original), stdin);
    original[strcspn(original, "\n")] = '\0';

    translate_string(original, alien);

    printf("Your English sentence in Alien language: %s\n", alien);

    printf("Oh the horror! My human language has been translated to alien language!!!\n");

    return 0;
}