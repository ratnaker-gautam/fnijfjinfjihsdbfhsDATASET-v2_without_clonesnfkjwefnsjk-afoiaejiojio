//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MORSE_SIZE 36

// Morse Code dictionary
const char* morseDict[MORSE_SIZE][2] = {
    {"A", ".-"}, {"B", "-..."}, {"C", "-.-."}, {"D", "-.."}, {"E", "."}, 
    {"F", "..-."}, {"G", "--."}, {"H", "...."}, {"I", ".."}, {"J", ".---"},
    {"K", "-.-"}, {"L", ".-.."}, {"M", "--"}, {"N", "-."}, {"O", "---"},
    {"P", ".--."}, {"Q", "--.-"}, {"R", ".-."}, {"S", "..."}, {"T", "-"},
    {"U", "..-"}, {"V", "...-"}, {"W", ".--"}, {"X", "-..-"}, {"Y", "-.--"}, 
    {"Z", "--.."}, {"0", "-----"}, {"1", ".----"}, {"2", "..---"}, {"3", "...--"}, 
    {"4", "....-"}, {"5", "....."}, {"6", "-...."}, {"7", "--..."}, {"8", "---.."},
    {"9", "----."}, {" ", "/"}
};

// Function to convert text to Morse Code
void textToMorse(const char* text, char* morseOutput) {
    morseOutput[0] = '\0'; // Initialize output string
    for(int i = 0; text[i] != '\0'; i++) {
        char ch = toupper(text[i]);
        for(int j = 0; j < MORSE_SIZE; j++) {
            if(morseDict[j][0][0] == ch) {
                strcat(morseOutput, morseDict[j][1]);
                strcat(morseOutput, " ");
                break;
            }
        }
    }
}

// Function to display instructions
void displayInstructions() {
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Enter your text (letters, numbers and spaces) to convert to Morse code.\n");
    printf("Type 'exit' to leave the program.\n\n");
}

// Main function
int main() {
    char input[256];
    char morseOutput[512];

    displayInstructions();
    
    while(1) {
        printf("Enter your text: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove trailing newline
        input[strcspn(input, "\n")] = 0;

        if(strcmp(input, "exit") == 0) {
            printf("Exiting... Thank you for using the Morse Code Converter!\n");
            break;
        }

        // Convert input text to Morse Code
        textToMorse(input, morseOutput);
        printf("Morse Code: %s\n\n", morseOutput);
    }

    return 0;
}