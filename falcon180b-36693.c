//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert text to Morse code
void text_to_morse(char* text, char* morse) {
    char* morse_codes = "ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789,.-?/:-=+*&^%$@! ";
    // Initialize the Morse code string to empty
    memset(morse, 0, strlen(text));
    // Loop through each character in the text string
    for (int i = 0; i < strlen(text); i++) {
        // Convert the character to uppercase
        char c = toupper(text[i]);
        // Check if the character is a letter or number
        if (c >= 'A' && c <= 'Z' || c >= '0' && c <= '9') {
            // Find the Morse code for the character in the Morse code table
            char* code = strchr(morse_codes, c);
            // If the Morse code is found, add it to the Morse code string
            if (code!= NULL) {
                strncat(morse, code, 1);
            }
        }
        // If the character is not a letter or number, add a space to the Morse code string
        else {
            strncat(morse, " ", 1);
        }
    }
}

// Function to print the Morse code string with a delay between each character
void print_morse(char* morse) {
    for (int i = 0; i < strlen(morse); i++) {
        char c = morse[i];
        // Convert the Morse code character to a signal type
        if (c == '.') {
            // Short signal
            printf("short ");
        }
        else if (c == '-') {
            // Long signal
            printf("long ");
        }
        else {
            // Space between signals
            printf("space ");
        }
        // Add a delay between each signal
        usleep(100000);
    }
}

int main() {
    // Example text to convert to Morse code
    char* text = "Romeo, Romeo, wherefore art thou Romeo?";
    // Initialize the Morse code string to empty
    char* morse = malloc(strlen(text) * sizeof(char));
    // Convert the text to Morse code
    text_to_morse(text, morse);
    // Print the Morse code with a delay between each signal
    printf("Morse code: ");
    print_morse(morse);
    free(morse);
    return 0;
}