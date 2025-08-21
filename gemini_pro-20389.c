//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the alien language dictionary
struct alien_dict {
    char *alien_word;
    char *english_word;
};

// Initialize the alien language dictionary
struct alien_dict dictionary[] = {
    {"alfb", "hello"},
    {"xxyz", "goodbye"},
    {"mnpq", "thank you"},
    {"uvw", "you're welcome"},
    {"rst", "please"},
    {"qrs", "excuse me"},
    {"nop", "I'm sorry"},
    {"lmn", "I don't understand"},
    {"abc", "yes"},
    {"def", "no"}
};

// Get the number of words in the dictionary
int get_num_words() {
    return sizeof(dictionary) / sizeof(dictionary[0]);
}

// Translate an alien word to English
char *translate_alien_to_english(char *alien_word) {
    // Loop through the dictionary to find the alien word
    for (int i = 0; i < get_num_words(); i++) {
        if (strcmp(alien_word, dictionary[i].alien_word) == 0) {
            return dictionary[i].english_word;
        }
    }

    // Return NULL if the alien word is not found
    return NULL;
}

// Translate an English word to Alien
char *translate_english_to_alien(char *english_word) {
    // Loop through the dictionary to find the English word
    for (int i = 0; i < get_num_words(); i++) {
        if (strcmp(english_word, dictionary[i].english_word) == 0) {
            return dictionary[i].alien_word;
        }
    }

    // Return NULL if the English word is not found
    return NULL;
}

// Get a line of text from the user
char *get_line() {
    char *line = NULL;
    size_t len = 0;
    getline(&line, &len, stdin);
    return line;
}

// Main function
int main() {
    // Get a line of text from the user
    char *line = get_line();

    // Loop through the line and translate each word
    char *word = strtok(line, " ");
    while (word != NULL) {
        // Translate the word to English
        char *english_word = translate_alien_to_english(word);

        // If the word is not found, print an error message
        if (english_word == NULL) {
            printf("Error: alien word '%s' not found\n", word);
        } else {
            // Print the English translation
            printf("%s ", english_word);
        }

        // Get the next word
        word = strtok(NULL, " ");
    }

    // Free the line of text
    free(line);

    return 0;
}