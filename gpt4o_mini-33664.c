//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATED_LENGTH 250

// Function prototypes
char* alienize(const char* word);
void translate_recursive(const char* sentence, char* translated, int index);
void to_lower_case(char* str);

int main() {
    char sentence[MAX_TRANSLATED_LENGTH];

    printf("Enter a sentence to translate into Alien Language:\n");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove the newline character from the end
    sentence[strcspn(sentence, "\n")] = 0;

    char translated[MAX_TRANSLATED_LENGTH] = "";
    translate_recursive(sentence, translated, 0);

    printf("Translated Alien Language:\n%s\n", translated);
    return 0;
}

// Recursive function to translate each word in the sentence
void translate_recursive(const char* sentence, char* translated, int index) {
    if (sentence[index] == '\0') {
        return; // Base case: end of the string
    }

    char word[MAX_WORD_LENGTH];
    int word_index = 0;

    // Extract the next word
    while (sentence[index] != ' ' && sentence[index] != '\0') {
        word[word_index++] = sentence[index++];
    }
    word[word_index] = '\0'; // Null-terminate the word

    // Translate the word into the alien language
    char* alien_word = alienize(word);

    // Add the translated word to the final string
    if (strlen(translated) > 0) {
        strcat(translated, " "); // Add space between words
    }
    strcat(translated, alien_word);

    // Recursive call for the next word
    translate_recursive(sentence, translated, index + (sentence[index] != '\0')); // Move past the space if exists
}

// Function to translate a single word into Alien Language
char* alienize(const char* word) {
    static char alien_word[MAX_WORD_LENGTH];
    int length = strlen(word);
    
    // Example transformation: Reverse the word and add alien suffix
    for (int i = 0; i < length; i++) {
        alien_word[i] = word[length - 1 - i]; // Reverse the word
    }
    
    // Add an alien suffix (for demonstration; changes can be made as needed)
    strcpy(alien_word + length, "Thrax"); // Append suffix "Thrax"
    
    return alien_word;
}