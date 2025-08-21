//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void toAlienLanguage(const char *input, char *output);
void convertWord(const char *word, char *translatedWord);
void appendAlienSound(char *word, const char *sound);

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a line of text in English:\n");
    
    // Collecting user input
    fgets(input, MAX_LENGTH, stdin);
    
    // Removing the newline character if present
    input[strcspn(input, "\n")] = 0;

    // Translating the input into alien language
    toAlienLanguage(input, output);
    
    // Displaying the result
    printf("Translated to Alien Language:\n%s\n", output);
    
    return 0;
}

void toAlienLanguage(const char *input, char *output) {
    char *word;
    char translatedWord[MAX_LENGTH] = "";
    char delimiter[] = " ";
    
    // Initialize output
    output[0] = '\0';

    // Tokenizing the input string into words
    word = strtok((char *)input, delimiter);
    while (word != NULL) {
        // Convert each word to alien language
        convertWord(word, translatedWord);

        // Append the translated word to the output
        strcat(output, translatedWord);
        strcat(output, " "); // Adding space between words
        
        // Get next word
        word = strtok(NULL, delimiter);
    }
}

void convertWord(const char *word, char *translatedWord) {
    // Make first letter uppercase and append "zorp" at the end
    translatedWord[0] = toupper(word[0]);
    strncpy(translatedWord + 1, word + 1, strlen(word) - 1);
    appendAlienSound(translatedWord, "zorp");
}

void appendAlienSound(char *word, const char *sound) {
    strcat(word, sound);
}