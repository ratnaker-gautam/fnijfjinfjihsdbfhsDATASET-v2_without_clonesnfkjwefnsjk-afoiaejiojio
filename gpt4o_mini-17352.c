//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Morse Code mapping
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---",
    ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..",   // a-z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."  // 0-9
};

// Fun function to convert character to Morse code
void charToMorse(char ch) {
    if (isalpha(ch)) {
        // Convert to uppercase to match the array index
        ch = toupper(ch);
        // Print Morse code for the alphabet
        printf("%s ", morseCode[ch - 'A']);
    } else if (isdigit(ch)) {
        // Print Morse code for digits
        printf("%s ", morseCode[ch - '0' + 26]);
    } else {
        // Handle non-mapping characters with a little flair
        printf("?? "); // For unknown characters
    }
}

// Function to fit our character to Morse conversion into a sentence
void textToMorse(const char *text) {
    printf("\n\nTranslating text to Morse Code...\n");
    printf("Beep-boop! This will be fun: \n");
    
    for (int i = 0; text[i] != '\0'; i++) {
        // Check for spaces and new lines
        if (text[i] == ' ') {
            printf("/ "); // A space in Morse is represented as "/"
        } else {
            charToMorse(text[i]);
        }
    }
    printf("\n\nTranslation complete! Don't you feel smart?\n");
}

int main() {
    char message[256];

    // The great Morse fun begins here
    printf("Welcome to the Hilarious Morse Code Translator 3000!\n");
    printf("-------------------------------------------------\n");
    printf("Please enter your favorite phrase, sentence, or a cry for help:\n");

    // Get the user's input text
    fgets(message, sizeof(message), stdin);
    
    // Trim newline character
    message[strcspn(message, "\n")] = 0;

    // Kick-off the translation
    textToMorse(message);

    // Light-hearted message about Morse code awareness
    printf("Remember, noises made in Morse may attract weird space robots...\n");
    printf("If they do arrive, just tell them 'SOS'.\n");
    
    return 0;
}