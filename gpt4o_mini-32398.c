//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define WORD_SIZE 32
#define DICTIONARY_SIZE 100

typedef struct {
    char *english;
    char *alien;
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE];
int dictionary_count = 0;

// Function to add a word to the dictionary
void add_entry(char *english, char *alien) {
    if (dictionary_count < DICTIONARY_SIZE) {
        dictionary[dictionary_count].english = strdup(english);
        dictionary[dictionary_count].alien = strdup(alien);
        dictionary_count++;
    } else {
        printf("Dictionary is full!\n");
    }
}

// Function to translate a single word from English to Alien
const char* translate(const char *english_word) {
    for (int i = 0; i < dictionary_count; i++) {
        if (strcmp(dictionary[i].english, english_word) == 0) {
            return dictionary[i].alien;
        }
    }
    return NULL; // Not found
}

// Function to process input and translate to Alien language
void translate_input(const char *input) {
    char word[WORD_SIZE];
    char *token = strtok((char *)input, " ");
    
    while (token != NULL) {
        const char *translated_word = translate(token);
        if (translated_word) {
            printf("%s ", translated_word);
        } else {
            printf("%s ", token); // If not found, print the original word
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to initialize the dictionary with some words
void initialize_dictionary() {
    add_entry("hello", "xalof");
    add_entry("world", "gyrin");
    add_entry("cat", "vifl");
    add_entry("dog", "torak");
    add_entry("computer", "yresh");
    add_entry("language", "quindar");
    add_entry("translate", "zoqiri");
    add_entry("alien", "sarnot");
    add_entry("friend", "daluma");
}

// Main function
int main() {
    char input[BUFFER_SIZE];
    
    initialize_dictionary();
    
    printf("Welcome to the Alien Language Translator!\n");
    printf("Type your English sentence and press Enter (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, BUFFER_SIZE, stdin);
        
        // Remove newline characters
        input[strcspn(input, "\n")] = '\0';
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        printf("Translated to Alien: ");
        translate_input(input);
    }

    // Free allocated memory for dictionary entries
    for (int i = 0; i < dictionary_count; i++) {
        free(dictionary[i].english);
        free(dictionary[i].alien);
    }

    printf("Thank you for using the Alien Language Translator. Goodbye!\n");
    return 0;
}