//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALIEN_LANG_TABLE_SIZE 256

// Alien language table
char alien_lang_table[ALIEN_LANG_TABLE_SIZE];

void init_alien_lang_table() {
    int i;

    // Initialize alien language table with random symbols
    for (i = 0; i < ALIEN_LANG_TABLE_SIZE; i++) {
        alien_lang_table[i] = '?' + (rand() % 'z' - 'a');
    }

    // Map English alphabets to random symbols in alien language table
    for (i = 'a'; i <= 'z'; i++) {
        alien_lang_table[i] = alien_lang_table[rand() % ALIEN_LANG_TABLE_SIZE];
    }

    alien_lang_table[' '] = '!';
    alien_lang_table['\0'] = '\0';
}

void print_alien_text(char *text) {
    int i;

    for (i = 0; text[i] != '\0'; i++) {
        putchar(alien_lang_table[text[i]]);
    }

    putchar('\n');
}

int main() {
    char input[100];

    srand(time(NULL)); // Seed random number generator

    // Initialize alien language table
    init_alien_lang_table();

    // Get input text from user
    printf("Enter English text: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input text
    input[strcspn(input, "\n")] = '\0';

    // Translate English text to alien language and print result
    print_alien_text(input);

    return 0;
}