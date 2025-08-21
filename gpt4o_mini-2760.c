//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: careful
#include <stdio.h>
#include <string.h>

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    switch (c) {
        case 'A': return ".-";
        case 'B': return "-...";
        case 'C': return "-.-.";
        case 'D': return "-..";
        case 'E': return ".";
        case 'F': return "..-.";
        case 'G': return "--.";
        case 'H': return "....";
        case 'I': return "..";
        case 'J': return ".---";
        case 'K': return "-.-";
        case 'L': return ".-..";
        case 'M': return "--";
        case 'N': return "-.";
        case 'O': return "---";
        case 'P': return ".--.";
        case 'Q': return "--.-";
        case 'R': return ".-.";
        case 'S': return "...";
        case 'T': return "-";
        case 'U': return "..-";
        case 'V': return "...-";
        case 'W': return ".--";
        case 'X': return "-..-";
        case 'Y': return "-.--";
        case 'Z': return "--..";
        case '1': return ".----";
        case '2': return "..---";
        case '3': return "...--";
        case '4': return "....-";
        case '5': return ".....";
        case '6': return "-....";
        case '7': return "--...";
        case '8': return "---..";
        case '9': return "----.";
        case '0': return "-----";
        case ' ': return " ";
        default: return ""; // For any unsupported character
    }
}

// Function to convert text to Morse code
void textToMorse(const char* text) {
    int length = strlen(text);
    for (int i = 0; i < length; i++) {
        char upperChar = text[i];
        
        // Convert to uppercase for consistency
        if (upperChar >= 'a' && upperChar <= 'z') {
            upperChar -= 32;
        }
        
        const char* morseCode = charToMorse(upperChar);
        
        // Print the Morse code
        if (strlen(morseCode) > 0) {
            printf("%s ", morseCode);
        }
        // Add a gap between letters
        if (upperChar != ' ') {
            printf(" ");
        }
    }
    printf("\n"); // New line at the end of conversion
}

// Main function for user interaction and processing
int main() {
    char inputText[256];
    
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter the text you want to convert (up to 255 characters):\n");
    
    // Getting user input
    fgets(inputText, sizeof(inputText), stdin);
    
    // Remove newline character from input
    size_t len = strlen(inputText);
    if (len > 0 && inputText[len - 1] == '\n') {
        inputText[len - 1] = '\0';
    }
    
    // Display the converted Morse code
    printf("Morse Code:\n");
    textToMorse(inputText);
    
    printf("Thank you for using the converter. Goodbye!\n");
    return 0;
}