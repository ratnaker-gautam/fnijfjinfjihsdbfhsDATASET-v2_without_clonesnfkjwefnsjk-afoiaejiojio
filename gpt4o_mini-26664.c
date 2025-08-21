//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function to convert a letter to "Cat Language"
char convertToCatLanguage(char ch) {
    switch (ch) {
        case 'a': return 'm';
        case 'e': return 'r';
        case 'i': return 'p';
        case 'o': return 's';
        case 'u': return 't';
        case 'A': return 'M';
        case 'E': return 'R';
        case 'I': return 'P';
        case 'O': return 'S';
        case 'U': return 'T';
        default: return ch; // Keep other letters as they are
    }
}

// Function to translate a given sentence to Cat Language
void translateToCatLanguage(char *input, char *output) {
    int i = 0;
    
    while (input[i] != '\0' && i < MAX_SIZE) {
        output[i] = convertToCatLanguage(input[i]);
        i++;
    }
    output[i] = '\0'; // Null-terminate the output string
}

// Main function
int main() {
    char inputText[MAX_SIZE];
    char catLanguageText[MAX_SIZE];
    
    printf("🌟 Welcome to the Happy Cat Language Translator! 🌟\n");
    printf("Please enter a sentence in English for translation:\n");
    
    // Get user input
    fgets(inputText, sizeof(inputText), stdin);
    inputText[strcspn(inputText, "\n")] = 0; // Remove trailing newline
    
    // Perform translation
    translateToCatLanguage(inputText, catLanguageText);
    
    printf("😸 Here is your translation in Cat Language: 😸\n");
    printf("%s\n", catLanguageText);
    
    // Add a little fun with some cat humor
    printf("😺 Did you know? Cats can make over 100 different sounds!\n");
    printf("🐾 Keep practicing your Cat Language, and you might just become a cat whisperer!\n");
    
    // End with a cute message
    printf("Thanks for using the Happy Cat Language Translator! Have a purr-fect day! 🐱✨\n");
    
    return 0;
}