//Falcon2-11B DATASET v1.0 Category: Alien Language Translator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define DICTIONARY_SIZE 1000

char alien_language[DICTIONARY_SIZE][50];
int alien_language_index = 0;

void generate_alien_word() {
    srand(time(0));
    int index = rand() % DICTIONARY_SIZE;
    strcpy(alien_language[alien_language_index], alien_language[index]);
    alien_language_index = index;
}

void translate_word(char* word) {
    char translated_word[50];
    int word_length = strlen(word);

    for (int i = 0; i < word_length; i++) {
        if (!isalpha(word[i])) {
            translated_word[i] = word[i];
        } else {
            translated_word[i] = toupper(word[i]);
        }
    }

    translated_word[word_length] = '\0';

    strcpy(alien_language[alien_language_index], translated_word);
    alien_language_index = alien_language_index % DICTIONARY_SIZE;
}

int main() {
    char input_word[50];
    char output_word[50];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a word to translate: ");
    fgets(input_word, 50, stdin);

    translate_word(input_word);
    printf("Translated word: %s\n", alien_language[alien_language_index]);

    printf("Enter a word to translate back to English: ");
    fgets(output_word, 50, stdin);

    strcpy(input_word, alien_language[alien_language_index]);
    translate_word(output_word);
    printf("Original word: %s\n", input_word);

    generate_alien_word();
    printf("Random word: %s\n", alien_language[alien_language_index]);

    return 0;
}