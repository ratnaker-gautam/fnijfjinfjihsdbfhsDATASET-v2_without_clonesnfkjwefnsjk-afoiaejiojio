//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 80
#define MAX_CHARACTERS 256

// Function to convert a character to its ASCII value
int char_to_ascii(char c) {
    return (int)c;
}

// Function to convert an ASCII value to its character representation
char ascii_to_char(int ascii) {
    return (char)ascii;
}

// Function to print the ASCII art
void print_ascii_art(char* ascii_art) {
    int i = 0;
    while (ascii_art[i]!= '\0') {
        printf("%c", ascii_art[i]);
        i++;
    }
}

int main() {
    char input_text[MAX_LINE_LENGTH];
    char ascii_art[MAX_LINE_LENGTH];
    int i = 0, j = 0;

    // Get input text from user
    printf("Enter the text to convert to ASCII art: ");
    fgets(input_text, MAX_LINE_LENGTH, stdin);

    // Remove newline character from input text
    input_text[strcspn(input_text, "\n")] = '\0';

    // Convert each character in the input text to its ASCII value
    for (i = 0; input_text[i]!= '\0'; i++) {
        ascii_art[j] = char_to_ascii(input_text[i]);
        j++;
    }

    // Print the ASCII art
    print_ascii_art(ascii_art);

    return 0;
}