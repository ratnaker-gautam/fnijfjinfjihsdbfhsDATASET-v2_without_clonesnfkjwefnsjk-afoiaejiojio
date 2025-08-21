//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: imaginative
#include <stdio.h>
#include <string.h>

// Declare Morse code representations for the alphabet
const char* morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..",   // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

// A map to link characters to their corresponding Morse code indices
int charToIndex(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';  // A-Z
    }
    if (c >= '0' && c <= '9') {
        return 26 + (c - '0');  // 0-9
    }
    return -1; // Return -1 for characters not in the Morse code table
}

// Function to convert text to Morse code
void textToMorse(const char* text) {
    printf("Translating the text: \"%s\" to Morse code...\n", text);
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        // Handling spaces
        if (c == ' ') {
            printf("/ "); // Indicate space in Morse
            continue;
        }
        // Convert to uppercase to match Morse code index
        if (c >= 'a' && c <= 'z') {
            c = c - ('a' - 'A');
        }
        int index = charToIndex(c);
        // Check if character is valid Morse input
        if (index != -1) {
            printf("%s ", morseCode[index]);
        } else {
            printf("? ");  // Unknown character representation
        }
    }
    printf("\n");
}

int main() {
    // Inspirational introduction
    printf("***** Welcome to the Enchanted Morse Code Translator! *****\n");
    printf("As you whisper your message, it will echo in the waltz of dots and dashes...\n");
    
    char text[256];  // Buffer to hold the input text
    printf("Please enter the text you wish to convert: ");
    fgets(text, sizeof(text), stdin);
    
    // Remove the newline character from the input
    text[strcspn(text, "\n")] = 0;

    // Start the magical translation
    textToMorse(text);
    
    printf("The stars now have your message. Farewell!\n");
    
    return 0;
}