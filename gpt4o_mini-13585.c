//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Morse Code Mapping
const char* morseCodeMap[36] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..",  // A-Z (0-25)
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."  // 0-9 (26-35)
};

// Function to convert text to Morse code
void textToMorse(const char* text) {
    for (int i = 0; text[i] != '\0'; i++) {
        char ch = toupper(text[i]);

        // A to Z and 0 to 9
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morseCodeMap[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morseCodeMap[ch - '0' + 26]);
        } else if (ch == ' ') {
            // Adding a space for word separation
            printf("   "); // Three spaces for a new word
        } else {
            printf("? "); // Unsupported characters will be represented by ?
        }
    }
    printf("\n");
}

// Main function to run our Morse code converter
int main() {
    char inputText[256];
    
    printf("🎉 Welcome to the Morse Code Converter! 🎉\n");
    printf("Type your message (max 255 characters) and see the surprise in Morse Code!\n");
    
    // Getting user input
    printf("Enter your text: ");
    fgets(inputText, sizeof(inputText), stdin);
    
    // Removing newline character if present
    inputText[strcspn(inputText, "\n")] = 0;
    
    // Surprise Announcement
    printf("\n🔔 You entered: \"%s\"\n", inputText);
    printf("🔥 Converting to Morse code... 🔥\n");
    
    // Convert to Morse Code
    textToMorse(inputText);
    
    // Surprise End
    printf("🎆 That's it! Enjoy your Morse code! 🎆\n");
    
    return 0;
}