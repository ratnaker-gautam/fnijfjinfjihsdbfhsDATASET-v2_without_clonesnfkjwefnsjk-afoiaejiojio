//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256

// Function to translate the text into Alien Language
void translateToAlien(const char *input, char *output) {
    int i, j = 0;
    
    for (i = 0; input[i] != '\0'; i++) {
        char currentChar = input[i];
        
        // Convert lower case vowels to alien vowels
        switch (tolower(currentChar)) {
            case 'a':
                output[j++] = 'α'; // Alien 'a'
                break;
            case 'e':
                output[j++] = 'ε'; // Alien 'e'
                break;
            case 'i':
                output[j++] = 'ι'; // Alien 'i'
                break;
            case 'o':
                output[j++] = 'ο'; // Alien 'o'
                break;
            case 'u':
                output[j++] = 'υ'; // Alien 'u'
                break;
            // Convert consonants to an alien sound
            default:
                if (isalpha(currentChar)) {
                    output[j++] = currentChar + 2; // Shift consonants
                } else {
                    output[j++] = currentChar; // Keep non-alphabetic characters intact
                }
                break;
        }
    }
    
    output[j] = '\0'; // Null-terminate the output string
}

// Function to print a cheerful greeting
void printGreeting() {
    printf("👽✨ Welcome to the Alien Language Translator! ✨👽\n");
    printf("Transform your earthly words into fascinating alien sounds!\n");
    printf("Let's embark on this linguistic adventure! 🚀🌌\n");
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT];

    printGreeting(); 
    
    printf("\nInput your Earth language here: ");
    fgets(input, MAX_INPUT, stdin);
    
    // Remove the newline character read by fgets (if any)
    input[strcspn(input, "\n")] = 0;

    translateToAlien(input, output);

    printf("\n🛸 Your alien language translation is: %s 🛸\n", output);
    printf("🎉 Thank you for using the Alien Language Translator! 🎉\n");
    
    return 0;
}