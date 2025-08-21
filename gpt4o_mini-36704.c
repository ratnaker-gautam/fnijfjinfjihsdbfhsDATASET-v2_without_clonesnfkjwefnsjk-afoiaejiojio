//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define DOT '.'
#define DASH '-'
#define SPACE ' '

typedef struct {
    char letter;
    char* morse;
} MorseCode;

MorseCode morseTable[] = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},   
    {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},  
    {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},  
    {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},  
    {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},     
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},  
    {'Y', "-.--"},  {'Z', "--.."},  {'1', ".----"}, {'2', "..---"}, 
    {'3', "...--"}, {'4', "....-"}, {'5', "....."}, {'6', "-...."}, 
    {'7', "--..."}, {'8', "---.."}, {'9', "----."}, {'0', "-----"},
    {' ', " "},     {'\0', NULL} 
};

void printCyberpunkBanner() {
    printf("***********************\n");
    printf("*  MORSE CODE CONVERTER  *\n");
    printf("*  IN A CYBERPUNK STYLE  *\n");
    printf("***********************\n");
    printf("=== Type your message to be converted ===\n");
}

void convertToMorse(char* message) {
    printf("Converted Morse Code:\n");
    for (int i = 0; message[i] != '\0'; i++) {
        char charUpper = toupper(message[i]);
        for (int j = 0; morseTable[j].letter != '\0'; j++) {
            if (morseTable[j].letter == charUpper) {
                printf("%s ", morseTable[j].morse);
                break;
            }
        }
    }
    printf("\n");
}

void processInput() {
    char* inputMessage = (char*)malloc(256 * sizeof(char));
    
    if (inputMessage == NULL) {
        perror("Failed to allocate memory.");
        exit(EXIT_FAILURE);
    }
    
    printCyberpunkBanner();
    printf("> ");
    fgets(inputMessage, 256, stdin);
    
    // Remove new line character if it exists
    size_t len = strlen(inputMessage);
    if (len > 0 && inputMessage[len - 1] == '\n') {
        inputMessage[len - 1] = '\0';
    }
    
    convertToMorse(inputMessage);
    free(inputMessage);
}

void run() {
    while (1) {
        processInput();
        printf("\nWould you like to convert another message? (y/n): ");
        char choice = getchar();
        getchar(); // consume trailing newline
        if (choice != 'y' && choice != 'Y') {
            break;
        }
        printf("\n");
    }
    printf("Thank you for using the Cyberpunk Morse Code Converter. Stay bright in the neon glow!\n");
}

int main() {
    run();
    return 0;
}