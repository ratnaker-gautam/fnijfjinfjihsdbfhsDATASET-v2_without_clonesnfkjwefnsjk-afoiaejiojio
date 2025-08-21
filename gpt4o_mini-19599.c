//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: funny
#include <stdio.h>
#include <string.h>

// The Morse code dictionary – where dots and dashes have their own language!
const char *morseCodeDict[36] = {
    ".-", // A
    "-...", // B
    "-.-.", // C
    "-..", // D
    ".", // E
    "..-.", // F
    "--.", // G
    "....", // H
    "..", // I
    ".---", // J
    "-.-", // K
    ".-..", // L
    "--", // M
    "-.", // N
    "---", // O
    ".--.", // P
    "--.-", // Q
    ".-.", // R
    "...", // S
    "-", // T
    "..-", // U
    "...-", // V
    ".--", // W
    "-..-", // X
    "-.--", // Y
    "--..", // Z
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----." // 9
};

void printMorse(char *inputText) {
    printf("✨  Morse Code Conversion Activated! 🌟\n");
    printf("🌈  Input text: \"%s\"\n", inputText);
    printf("🔍  Morse Code Equivalent: ");
    
    for (int i = 0; inputText[i] != '\0'; i++) {
        char ch = inputText[i];
        
        // Convert to uppercase to match the dictionary
        if (ch >= 'a' && ch <= 'z') {
            ch -= 32; // Because why not convert lowercase letters to uppercase!
        }
        
        // Check if the character is a letter or number
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morseCodeDict[ch - 'A']); // Position in array is offset by 'A'
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morseCodeDict[ch - '0' + 26]); // Numbers start from position 26
        } else if (ch == ' ') {
            printf(" / "); // Space between words!
        } else {
            printf("❌ ");
        }
    }
    
    printf("\n🎉  Morse code party complete! 🎊\n");
}

int main() {
    char textToConvert[100];

    // Let's hold hands, skip in a field, and pick some text to convert!
    printf("🎵  Welcome to the Morse Code Converter! 🎵\n");
    printf("💌  Please enter the text you would like to convert: ");
    
    // Getting input from our lovely users
    fgets(textToConvert, sizeof(textToConvert), stdin);
    
    // Remove the newline character at the end of the input if it exists
    textToConvert[strcspn(textToConvert, "\n")] = 0; 
    
    // It's time, let's do this conversion!
    printMorse(textToConvert);
    
    printf("🚀  Thank you for using the Morse Code Converter! Come back for more fun! 🎈\n");
    return 0; // End of the line; no errors detected, only laughter!
}