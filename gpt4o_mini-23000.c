//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length for a Cat Language phrase
#define MAX_PHRASE_LENGTH 256

// Function to translate a normal phrase to Cat Language
void translateToCat(const char* input, char* output) {
    int i, j = 0;
    for (i = 0; input[i] != '\0'; i++) {
        // Append 'Meow' for vowels
        if (input[i] == 'a' || input[i] == 'e' || input[i] == 'i' || 
            input[i] == 'o' || input[i] == 'u' || 
            input[i] == 'A' || input[i] == 'E' || input[i] == 'I' || 
            input[i] == 'O' || input[i] == 'U') {
            strcpy(&output[j], "Meow");
            j += 4; // Length of "Meow" is 4
        } else {
            // Append the corresponding consonant
            output[j] = input[i];
            j++;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Function to get the user input
void getUserInput(char* phrase) {
    printf("Enter a phrase to translate to Cat Language: ");
    fgets(phrase, MAX_PHRASE_LENGTH, stdin);
    // Remove newline character if present
    phrase[strcspn(phrase, "\n")] = '\0';
}

// Function to display the translated phrase
void displayTranslation(const char* original, const char* translated) {
    printf("\nOriginal Phrase: %s\n", original);
    printf("Translated Phrase: %s\n", translated);
}

int main() {
    char phrase[MAX_PHRASE_LENGTH];
    char translatedPhrase[MAX_PHRASE_LENGTH * 5]; // Assuming 'Meow' replaces vowels

    // Get user input
    getUserInput(phrase);
    
    // Translate the phrase to Cat Language
    translateToCat(phrase, translatedPhrase);
    
    // Display the original and translated phrases
    displayTranslation(phrase, translatedPhrase);

    // Optionally, read and translate multiple phrases until the user decides to quit
    char choice;
    do {
        printf("\nWould you like to translate another phrase? (y/n): ");
        choice = getchar();
        getchar(); // Clear the newline character from the input buffer
        
        if (choice == 'y' || choice == 'Y') {
            getUserInput(phrase);
            translateToCat(phrase, translatedPhrase);
            displayTranslation(phrase, translatedPhrase);
        }
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Cat Language Translator!\n");
    return 0;
}