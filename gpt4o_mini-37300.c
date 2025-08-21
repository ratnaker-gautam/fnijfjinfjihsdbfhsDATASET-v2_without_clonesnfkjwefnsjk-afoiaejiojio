//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to convert a character to Morse code
const char* char_to_morse(char c) {
    const char* morse_code[] = {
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

    if (c >= 'A' && c <= 'Z') {
        return morse_code[c - 'A'];
    } else if (c >= 'a' && c <= 'z') {
        return morse_code[c - 'a'];
    } else if (c == ' ') {
        return " "; // Just return a space for a blank
    } else {
        return ""; // For unsupported characters, return an empty string
    }
}

// Fun function to sprinkle some amusing commentary
void make_it_funny() {
    printf("Converting text to Morse Code!\n");
    printf("It’s like playing charades with a telegraph!\n");
    printf("Your fingers better be ready, here we go...\n\n");
}

// The legendary function to convert the input text to Morse
void text_to_morse(const char* input) {
    printf("Sending your secret message:\n");

    for (size_t i = 0; i < strlen(input); i++) {
        const char* morse = char_to_morse(input[i]);
        
        if (strlen(morse) > 0) {
            printf("%s ", morse);
        } else {
            printf("[?] "); // Unknown character
        }
    }
    printf("\n\nIt’s alive! Your message in Morse: %s\n", input);
}

// Hello, fellow coder! Time to decode your input text
int main() {
    make_it_funny(); // Sprinkle some laughter in the air

    char input[256];
    printf("What secret message do you want to send to the Morse squirrels? ");
    fgets(input, sizeof(input), stdin);
    
    // Removing trailing newline character from input
    input[strcspn(input, "\n")] = 0;

    if (strlen(input) == 0) {
        printf("Uh-oh! You forgot to input something!\n");
        printf("Even squirrels need a message to work with!\n");
        return 1;
    }
    
    text_to_morse(input);
    
    printf("Morse Code has been sent to the invisible squirrels in the sky!\n");
    printf("Next time, send them some nuts too! They love that!\n");
    
    return 0;
}