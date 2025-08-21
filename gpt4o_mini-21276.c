//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define DOT '.'
#define DASH '-'
#define SPACE ' '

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

void paranoid_sleep(int seconds) {
    for (int i = 0; i < seconds; i++) {
        printf("Waiting... Is someone watching? %d...\n", i + 1);
        sleep(1);
    }
}

void print_morse_code(char *input) {
    char *ptr;
    for (ptr = input; *ptr != '\0'; ptr++) {
        char upper_char = toupper(*ptr);
        if (upper_char >= 'A' && upper_char <= 'Z') {
            printf("%s ", morse_code[upper_char - 'A']);
        } else if (upper_char == SPACE) {
            printf("/ "); // Representing space between words
        } else {
            printf("!_IGNORE_! "); // Paranoia kicks in, ignoring unrecognized chars
        }
    }
    printf("\n");
}

void take_input(char *input_buffer, size_t size) {
    printf("What text should I convert to Morse code? (Type carefully...)\n");
    fgets(input_buffer, size, stdin);

    // Remove newline character if present
    size_t len = strlen(input_buffer);
    if (len > 0 && input_buffer[len - 1] == '\n') {
        input_buffer[len - 1] = '\0';
    }
}

int main() {
    char input[MAX_INPUT];

    printf("========== MORSE CODE TRANSLATOR ==========\n");
    printf("But wait... don’t let anyone know what you are doing!\n");
    
    take_input(input, sizeof(input));
    
    printf("You typed: %s\n", input);
    paranoid_sleep(2);

    printf("Converting text to Morse code...\n");
    paranoid_sleep(3);

    print_morse_code(input);
    printf("Conversion complete! Or is it?...\n");

    // Final paranoia...
    for (int i = 0; i < 5; i++) {
        printf("Are you sure this was safe? %d\n", i + 1);
        paranoid_sleep(1);
    }

    printf("Stay alert. Always be cautious!\n");
    return 0;
}