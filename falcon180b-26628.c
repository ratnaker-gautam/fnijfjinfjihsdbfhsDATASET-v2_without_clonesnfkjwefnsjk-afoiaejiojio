//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 30

struct word {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
};

int main() {
    struct word dictionary[MAX_WORDS];
    int num_words = 0;
    char input_word[MAX_WORD_LENGTH];
    char input_sentence[1000];
    int i;

    // Initialize dictionary with a few words
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "greetings");
    num_words++;

    strcpy(dictionary[1].english, "goodbye");
    strcpy(dictionary[1].alien, "farewell");
    num_words++;

    strcpy(dictionary[2].english, "thank");
    strcpy(dictionary[2].alien, "gratitude");
    num_words++;

    strcpy(dictionary[3].english, "you");
    strcpy(dictionary[3].alien, "you");
    num_words++;

    // Prompt user for input sentence
    printf("Enter a sentence to translate: ");
    fgets(input_sentence, 1000, stdin);

    // Tokenize sentence into words
    char *token = strtok(input_sentence, " ");
    while (token!= NULL) {
        // Check if word is in dictionary
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                // Replace English word with alien word
                strcpy(input_sentence, strtok(NULL, " "));
                strcat(input_sentence, " ");
                strcat(input_sentence, dictionary[i].alien);
                strcat(input_sentence, " ");
                break;
            }
        }
        if (i == num_words) {
            // Word not found in dictionary, leave as is
            strcat(input_sentence, " ");
        }
        token = strtok(NULL, " ");
    }

    // Output translated sentence
    printf("Translated sentence: %s\n", input_sentence);

    return 0;
}