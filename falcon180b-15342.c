//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

// Define the alien language alphabet
#define ALIEN_ALPHABET_SIZE 26
char alien_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// Define the English language alphabet
#define ENGLISH_ALPHABET_SIZE 26
char english_alphabet[] = "abcdefghijklmnopqrstuvwxyz";

// Define the translation table
char translation_table[ENGLISH_ALPHABET_SIZE][ALIEN_ALPHABET_SIZE];

// Initialize the translation table
void init_translation_table() {
    for (int i = 0; i < ENGLISH_ALPHABET_SIZE; i++) {
        for (int j = 0; j < ALIEN_ALPHABET_SIZE; j++) {
            translation_table[i][j] = alien_alphabet[j];
        }
    }
}

// Translate an English word to the alien language
void translate_word(char* word) {
    for (int i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            word[i] = translation_table[tolower(word[i]) - 'a'][rand() % ALIEN_ALPHABET_SIZE];
        }
    }
}

// Translate an English sentence to the alien language
void translate_sentence(char* sentence) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        translate_word(word);
        printf("%s ", word);
        word = strtok(NULL, " ");
    }
    printf("\n");
}

// Main function
int main() {
    srand(time(NULL));
    init_translation_table();

    char sentence[1000];
    printf("Enter an English sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    translate_sentence(sentence);

    return 0;
}