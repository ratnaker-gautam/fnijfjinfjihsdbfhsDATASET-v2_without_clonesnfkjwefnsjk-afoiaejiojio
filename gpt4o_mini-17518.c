//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 100

// Morse code struct for each character
typedef struct {
    char letter;
    char *morse;
} MorseCode;

// Function to initialize Morse code mapping
void initializeMorse(MorseCode *morseArray) {
    morseArray[0].letter = 'A'; morseArray[0].morse = ".-";
    morseArray[1].letter = 'B'; morseArray[1].morse = "-...";
    morseArray[2].letter = 'C'; morseArray[2].morse = "-.-.";
    morseArray[3].letter = 'D'; morseArray[3].morse = "-..";
    morseArray[4].letter = 'E'; morseArray[4].morse = ".";
    morseArray[5].letter = 'F'; morseArray[5].morse = "..-.";
    morseArray[6].letter = 'G'; morseArray[6].morse = "--.";
    morseArray[7].letter = 'H'; morseArray[7].morse = "....";
    morseArray[8].letter = 'I'; morseArray[8].morse = "..";
    morseArray[9].letter = 'J'; morseArray[9].morse = ".---";
    morseArray[10].letter = 'K'; morseArray[10].morse = "-.-";
    morseArray[11].letter = 'L'; morseArray[11].morse = ".-..";
    morseArray[12].letter = 'M'; morseArray[12].morse = "--";
    morseArray[13].letter = 'N'; morseArray[13].morse = "-.";
    morseArray[14].letter = 'O'; morseArray[14].morse = "---";
    morseArray[15].letter = 'P'; morseArray[15].morse = ".--.";
    morseArray[16].letter = 'Q'; morseArray[16].morse = "--.-";
    morseArray[17].letter = 'R'; morseArray[17].morse = ".-.";
    morseArray[18].letter = 'S'; morseArray[18].morse = "...";
    morseArray[19].letter = 'T'; morseArray[19].morse = "-";
    morseArray[20].letter = 'U'; morseArray[20].morse = "..-";
    morseArray[21].letter = 'V'; morseArray[21].morse = "...-";
    morseArray[22].letter = 'W'; morseArray[22].morse = ".--";
    morseArray[23].letter = 'X'; morseArray[23].morse = "-..-";
    morseArray[24].letter = 'Y'; morseArray[24].morse = "-.--";
    morseArray[25].letter = 'Z'; morseArray[25].morse = "--..";
    
    morseArray[26].letter = '0'; morseArray[26].morse = "-----";
    morseArray[27].letter = '1'; morseArray[27].morse = ".----";
    morseArray[28].letter = '2'; morseArray[28].morse = "..---";
    morseArray[29].letter = '3'; morseArray[29].morse = "...--";
    morseArray[30].letter = '4'; morseArray[30].morse = "....-";
    morseArray[31].letter = '5'; morseArray[31].morse = ".....";
    morseArray[32].letter = '6'; morseArray[32].morse = "-....";
    morseArray[33].letter = '7'; morseArray[33].morse = "--...";
    morseArray[34].letter = '8'; morseArray[34].morse = "---..";
    morseArray[35].letter = '9'; morseArray[35].morse = "----.";
}

// Function to convert text to Morse code
void textToMorse(char *text, MorseCode *morseArray) {
    for (int i = 0; i < strlen(text); i++) {
        char ch = toupper(text[i]);
        if (ch == ' ') {
            printf("   "); // Three spaces for space
            continue;
        }
        
        for (int j = 0; j < 36; j++) {
            if (morseArray[j].letter == ch) {
                printf("%s ", morseArray[j].morse);
                break;
            }
        }
    }
    printf("\n");
}

int main() {
    MorseCode morseArray[36];
    initializeMorse(morseArray);
    
    char text[MAX_TEXT_LENGTH];
    
    printf("Enter a text to convert to Morse code (max %d characters): ", MAX_TEXT_LENGTH - 1);
    fgets(text, MAX_TEXT_LENGTH, stdin);
    
    // Remove newline character if exists
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
    
    printf("Morse Code:\n");
    textToMorse(text, morseArray);
    
    return 0;
}