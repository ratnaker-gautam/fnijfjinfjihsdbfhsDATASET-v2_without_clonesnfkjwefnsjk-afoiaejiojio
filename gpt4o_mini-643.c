//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_WORDS 100
#define MAX_LENGTH 50

// A structure to hold our vocabulary mapping
typedef struct {
    char *english;
    char *alien;
} Vocabulary;

// Sample vocabulary for the Alien Language
Vocabulary vocabulary[] = {
    {"hello", "zarg"},
    {"friend", "glor"},
    {"computer", "frindle"},
    {"language", "xalith"},
    {"alien", "grath"},
    {"earth", "plok"},
    {"goodbye", "shard"},
    {"yes", "vor"},
    {"no", "nix"},
    {"please", "brih"}
};

int vocab_size = sizeof(vocabulary) / sizeof(Vocabulary);

// Function to find the alien word for a given English word
char* translate_to_alien(const char* english_word) {
    for (int i = 0; i < vocab_size; i++) {
        if (strcmp(english_word, vocabulary[i].english) == 0) {
            return vocabulary[i].alien;
        }
    }
    return NULL; // Return NULL if the word is not found
}

// Function to split a sentence into words
int split_into_words(const char* sentence, char words[MAX_WORDS][MAX_LENGTH]) {
    int count = 0;
    const char* delimiter = " ";
    char* token;
    char* sentence_copy = strdup(sentence);
    
    token = strtok(sentence_copy, delimiter);
    while (token != NULL && count < MAX_WORDS) {
        strncpy(words[count], token, MAX_LENGTH - 1);
        words[count][MAX_LENGTH - 1] = '\0'; // Ensure null termination
        count++;
        token = strtok(NULL, delimiter);
    }
    free(sentence_copy);
    return count;
}

// Function to translate a sentence into alien language
void translate_sentence(const char* sentence) {
    char words[MAX_WORDS][MAX_LENGTH];
    int word_count = split_into_words(sentence, words);

    printf("Original Sentence: %s\n", sentence);
    printf("Translated Sentence: ");

    for (int i = 0; i < word_count; i++) {
        char *alien_word = translate_to_alien(words[i]);
        if (alien_word != NULL) {
            printf("%s ", alien_word);
        } else {
            // If the word is not in the vocabulary, keep it as is
            printf("%s ", words[i]);
        }
    }
    printf("\n");
}

// Main function to drive the translator
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Type a sentence in English and see it translated to Alien language.\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("Enter a sentence: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove the newline character from the end
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop if user types 'exit'
        }

        translate_sentence(input);
    }

    printf("Thank you for using the Alien Language Translator!\n");
    return 0;
}