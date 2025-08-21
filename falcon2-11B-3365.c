//Falcon2-11B DATASET v1.0 Category: Text to Morse code conversion ; Style: scientific
#include <stdio.h>
#include <string.h>

// Function to convert a string to Morse code
void convertToMorse(char *str) {
    // Define Morse code for each character
    char *morseCode = ".- -... -.-. -.....-. --........--- -.-.-.. -- -. ---.--. --.-.-.... -..-...-.-- -..- -.-- --.. -. --.-.-.-.-.-.. -";
    int len = strlen(morseCode);
    int i, j;
    
    // Convert each character to Morse code
    for (i = 0; i < strlen(str); i++) {
        for (j = 0; j < len; j++) {
            if (strcmp(morseCode + j * 2, str + i) == 0) {
                printf("%s", morseCode + j * 2);
                break;
            }
        }
    }
}

// Function to convert a string to Morse code
void convertToMorse2(char *str) {
    // Define Morse code for each character
    char *morseCode = ".- -... -.-. -.....-. --........--- -.-.-.. -- -. ---.--. --.-.-.... -..-...-.-- -..- -.-- --.. -. --.-.-.-.-.-.. -";
    int len = strlen(morseCode);
    int i, j;
    
    // Convert each character to Morse code
    for (i = 0; i < strlen(str); i++) {
        for (j = 0; j < len; j++) {
            if (strcmp(morseCode + j * 2, str + i) == 0) {
                printf("%s", morseCode + j * 2);
                break;
            }
        }
    }
}

int main() {
    char str[100];
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove trailing newline character
    
    // Convert string to Morse code using function
    convertToMorse(str);
    convertToMorse2(str);
    
    return 0;
}