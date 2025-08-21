//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define DOT '.'
#define DASH '-'

// Define Morse code mappings
const char *morseCodeMap[36] = {
    "._",   // A
    "_...", // B
    "_._.", // C
    "_..",  // D
    ".",    // E
    ".._.", // F
    "__.",  // G
    "....", // H
    "..",   // I
    ".___", // J
    "_._",  // K
    "._..", // L
    "__",   // M
    "_.",   // N
    "__",   // O
    ".__.", // P
    "__..", // Q
    "._.",  // R
    "...",  // S
    "_",    // T
    ".._",  // U
    "..._", // V
    ".__",  // W
    "_.._", // X
    "_.__", // Y
    "__..", // Z
    "_____","0",
    ".____","1",
    "..___","2",
    "...__","3",
    "...._","4",
    ".....","5",
    "_....","6",
    "__...","7",
    "___..","8",
    "____.","9"
};

void printMorseCode(const char *input) {
    for (int i = 0; input[i]; i++) {
        char upperChar = toupper(input[i]);
        if (upperChar >= 'A' && upperChar <= 'Z') {
            // 'A' is 0, 'B' is 1, ..., 'Z' is 25
            printf("%s ", morseCodeMap[upperChar - 'A']);
        } else if (isdigit(upperChar)) {
            // '0' is 26, '1' is 27, ..., '9' is 35
            printf("%s ", morseCodeMap[upperChar - '0' + 26]);
        } else if (isspace(upperChar)) {
            printf("   ");  // Three spaces for a word gap in Morse
        } else {
            printf("? ");    // Use '?' for unrecognized characters
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to the Morse code converter!\n");
    printf("Enter your text (max %d characters): ", MAX_INPUT_SIZE - 1);
    fgets(input, sizeof(input), stdin);

    // Remove newline character from the end of input
    input[strcspn(input, "\n")] = 0;

    printf("Morse Code: ");
    printMorseCode(input);

    return 0;
}