//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 256

// An enlightened guild of Morse code scholars, who have crafted the following scroll of symbols.
const char *morse_code[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--.."  // Z
};

// The tome of letters and their Morse representations
const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// A sage function that begets a string of Morse code from the royal input text
void convert_to_morse(const char *input) {
    // Noble purpose: to scribe the Morse code representation of the input
    printf("Morse Code of the given text is:\n");
    
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]); // Convert to uppercase
        if ('A' <= ch && ch <= 'Z') {
            // The noble letter's corresponding Morse code is summoned forth
            printf("%s ", morse_code[ch - 'A']);
        } else if (ch == ' ') {
            // A space between words is represented by an increased silence
            printf("  ");
        } // Other characters are not processed, as is the custom of our order.
    }
    
    printf("\n");
}

// A function to enlighten the seekers with the purpose of our crafting
void display_help() {
    printf("Verily! This program converts plain text to Morse code.\n");
    printf("Be thou aware, only the letters A-Z are honored in this noble tradition.\n");
    printf("Input: A string of text (Be warned, other characters shall be ignored!)\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];

    // Let the seekers invoke knowledge or help
    display_help();

    // Seek input from the users
    printf("Please, enter your message (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, sizeof(input), stdin);

    // As the winds of fate decide, remove the trailing newline
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }

    // The council convenes to convert the input into Morse code
    convert_to_morse(input);

    return 0; // The program concludes with a bow to the codes of the land
}