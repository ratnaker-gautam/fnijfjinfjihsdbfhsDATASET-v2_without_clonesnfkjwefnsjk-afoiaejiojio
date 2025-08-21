//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: irregular
#include <stdio.h>
#include <string.h>

// Define Morse code representations for each letter and digit
#define MORSE_CODE {'A', ".-", 'B', "-...", 'C', "-.-.", 'D', "-..", \
                   'E', ".", 'F', "..-.", 'G', "--.", 'H', "....", \
                   'I', "..", 'J', ".---", 'K', "-.-", 'L', ".-..", \
                   'M', "--", 'N', "-.", 'O', "---", 'P', ".--.", \
                   'Q', "--.-", 'R', ".-.", 'S', "...", 'T', "-", \
                   'U', "..-", 'V', "...-", 'W', ".--", 'X', "-..-", \
                   'Y', "-.--", 'Z', "--..", '0', "-----", '1', ".----", \
                   '2', "..---", '3', "...--", '4', "....-", '5', ".....", \
                   '6', "-....", '7', "--...", '8', "---..", '9', "----."}

// Function prototypes
void convertToMorse(const char *input);
void printMorse(char character);
void toLowerCase(char *character);

// Main Program
int main(void) {
    char input[100];

    printf("************************************************************************\n");
    printf("*                 Welcome to the C Morse Code Converter!              *\n");
    printf("************************************************************************\n");
    printf("Enter the text to convert to Morse code: \n");
    fgets(input, sizeof(input), stdin);
    
    // Remove new line character from fgets if present
    input[strcspn(input, "\n")] = 0;

    printf("Your input: %s\n", input);
    printf("Morse Code:\n");

    convertToMorse(input);

    printf("\n************************************************************************\n");
    printf("*                       Thank you for using our converter!             *\n");
    printf("************************************************************************\n");
    
    return 0;
}

// Function to convert input string to Morse code
void convertToMorse(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        char character = input[i];
        toLowerCase(&character);
        printMorse(character);
    }
}

// Function to print the Morse code for the given character
void printMorse(char character) {
    const char *morseTable[36][2] = MORSE_CODE;

    // Check if the character is a letter or digit
    int found = 0;
    for (int i = 0; i < 36; i++) {
        if (character == morseTable[i][0]) {
            printf("%s ", morseTable[i][1]);
            found = 1;
            break;
        }
    }

    // If character is not found in Morse table, print a space
    if (!found && character == ' ') {
        printf("/ "); // Delimiter for space
    }
}

// Convert character to lowercase
void toLowerCase(char *character) {
    if (*character >= 'A' && *character <= 'Z') {
        *character += 'a' - 'A';
    }
}