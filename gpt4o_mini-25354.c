//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_TRANSLATION_LENGTH 500
#define MAX_INPUT_LENGTH 1000

// Function to convert an English word to Alien Language
void translateToAlien(const char *englishWord, char *alienWord) {
    int length = strlen(englishWord);
    // Let's create alien language rules: 
    // Replace vowels with 'z', double consonants, and append "ox" to every word.
    int j = 0;
    
    for (int i = 0; i < length; i++) {
        char currentChar = tolower(englishWord[i]);
        
        // Check for vowels and replace them with 'z'
        if (currentChar == 'a' || currentChar == 'e' || currentChar == 'i' || 
            currentChar == 'o' || currentChar == 'u') {
            alienWord[j++] = 'z';
        } else {
            // Double consonants
            alienWord[j++] = currentChar;
            alienWord[j++] = currentChar;
        }
    }
    
    // Append "ox" to the alien word
    alienWord[j++] = 'o';
    alienWord[j++] = 'x';
    alienWord[j] = '\0'; // Null terminate the string
}

// Main function to handle user input and output the translation
int main() {
    printf("Welcome to the Intergalactic Alien Language Translator!\n");
    printf("Enter your English sentences and watch them transform into alien tongue.\n");
    
    char inputSentence[MAX_INPUT_LENGTH];
    
    // Loop to keep translating until the user decides to exit
    while (1) {
        printf("Enter an English sentence (or type 'exit' to leave): ");
        fgets(inputSentence, sizeof(inputSentence), stdin);
        
        // Remove newline character from the input if present
        inputSentence[strcspn(inputSentence, "\n")] = 0;
        
        // Check for exit command
        if (strcmp(inputSentence, "exit") == 0) {
            break;
        }
        
        // Prepare to parse the input
        char *token = strtok(inputSentence, " ");
        char alienTranslation[MAX_TRANSLATION_LENGTH] = "";
        
        // Process each word in the input sentence
        while (token != NULL) {
            char alienWord[MAX_WORD_LENGTH] = "";
            translateToAlien(token, alienWord);
            strcat(alienTranslation, alienWord);
            strcat(alienTranslation, " "); // add a space after each translated word
            token = strtok(NULL, " ");
        }
        
        // Print the alien translation
        printf("Alien Translation: %s\n", alienTranslation);
    }
    
    printf("Thank you for using the Intergalactic Translator. Until we meet again!\n");
    return 0;
}