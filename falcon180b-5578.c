//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000 // Maximum length of input string

// Function to convert a character to Morse code
char toMorse(char c) {
    switch(c) {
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
        case '0': return "-----";
        case '1': return ".----";
        case '2': return "..---";
        case '3': return "...--";
        case '4': return "....-";
        case '5': return ".....";
        case '6': return "-....";
        case '7': return "--...";
        case '8': return "---..";
        case '9': return "----.";
        default: return ""; // Return empty string for invalid input
    }
}

// Function to convert a string to Morse code
void toMorseCode(char* str) {
    int len = strlen(str);
    for(int i=0; i<len; i++) {
        char c = toupper(str[i]); // Convert to uppercase
        if(isalpha(c)) {
            printf("%s ", toMorse(c));
        } else {
            printf(" ");
        }
    }
}

// Main function
int main() {
    char str[MAX_LENGTH];
    printf("Enter a string to convert to Morse code: ");
    fgets(str, MAX_LENGTH, stdin); // Read input string from user
    str[strcspn(str, "\n")] = '\0'; // Remove newline character from input string
    toMorseCode(str); // Convert input string to Morse code
    return 0;
}