//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_INPUT 100
#define DOT '.'
#define DASH '-'
#define SPACE ' '

const char *morse_code[] = {
    ".-",    // A
    "-...",  // B
    "-.-.",  // C
    "-..",   // D
    ".",     // E
    "..-.",  // F
    "--.",   // G
    "....",  // H
    "..",    // I
    ".---",  // J
    "-.-",   // K
    ".-..",  // L
    "--",    // M
    "-.",    // N
    "---",   // O
    ".--.",  // P
    "--.-",  // Q
    ".-.",   // R
    "...",   // S
    "-",     // T
    "..-",   // U
    "...-",  // V
    ".--",   // W
    "-..-",  // X
    "-.--",  // Y
    "--.."   // Z
};

const char *morse_number[] = {
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----."  // 9
};

char to_uppercase(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c;
}

void convert_to_morse(const char *input, char *output) {
    int spot = 0; // The secret corridor of our Morse code "memory vault"
    for (int i = 0; input[i] != '\0'; i++) {
        char current_char = to_uppercase(input[i]);

        if (current_char >= 'A' && current_char <= 'Z') {
            // Map letters to Morse code
            int index = current_char - 'A';
            strcpy(&output[spot], morse_code[index]);
            spot += strlen(morse_code[index]);
            output[spot++] = SPACE; // Space after each letter
        } else if (current_char >= '0' && current_char <= '9') {
            // Map numbers to Morse code
            int index = current_char - '0';
            strcpy(&output[spot], morse_number[index]);
            spot += strlen(morse_number[index]);
            output[spot++] = SPACE; // Space after each number
        } else if (current_char == ' ') {
            // A space means a space, in Morse speak
            output[spot++] = SPACE; // More space for more space!
        }
    }
    output[spot] = '\0'; // The grand finale of our Morse masterpiece
}

int main() {
    char input[MAX_INPUT];
    char output[MAX_INPUT * 5]; // Enough space for Morse, or your money back!

    printf("Morse Code Madness!\n");
    printf("Give me something to swirl around in Morse code: ");
    fgets(input, MAX_INPUT, stdin);
    
    // Remove the newline character from fgets input
    input[strcspn(input, "\n")] = 0;

    convert_to_morse(input, output);

    printf("Your text, turned into Morse Code magic: \n%s\n", output);
    
    printf("Remember: In Morse Code,  ... literally means 'S'! What a twist!\n");
    return 0;
}