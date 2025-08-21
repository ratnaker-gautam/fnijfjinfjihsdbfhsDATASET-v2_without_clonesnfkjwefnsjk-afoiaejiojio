//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 20

// Define the maximum number of words in a sentence
#define MAX_SENTENCE_LENGTH 100

// Define the alien language dictionary
const char* alien_words[] = {"Zorblatt", "Flarbnik", "Gronk", "Snarfle", "Blibber", "Plooble", "Mungo", "Fizzbin", "Drooble", "Glumph"};
const int num_alien_words = sizeof(alien_words) / sizeof(alien_words[0]);

// Function to check if a word is in the alien language dictionary
bool is_alien_word(const char* word) {
    for (int i = 0; i < num_alien_words; i++) {
        if (strcmp(word, alien_words[i]) == 0) {
            return true;
        }
    }
    return false;
}

// Function to translate a sentence to alien language
void translate_sentence(const char* input_sentence, char* output_sentence) {
    strcpy(output_sentence, "");
    char* word = strtok(input_sentence, " ");
    while (word!= NULL) {
        if (is_alien_word(word)) {
            strcat(output_sentence, word);
            strcat(output_sentence, " ");
        } else {
            char* translated_word = malloc(MAX_WORD_LENGTH * sizeof(char));
            int j = 0;
            while (isalpha(word[j])) {
                translated_word[j] = toupper(word[j]);
                j++;
            }
            translated_word[j] = '\0';
            strcat(output_sentence, translated_word);
            strcat(output_sentence, " ");
            free(translated_word);
        }
        word = strtok(NULL, " ");
    }
}

int main() {
    char input_sentence[MAX_SENTENCE_LENGTH];
    char output_sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence to translate to alien language: ");
    fgets(input_sentence, MAX_SENTENCE_LENGTH, stdin);

    translate_sentence(input_sentence, output_sentence);

    printf("Translated sentence: %s\n", output_sentence);

    return 0;
}