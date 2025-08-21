//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 80

// Function to convert a character to its ASCII value
int char_to_ascii(char c) {
    if (isalpha(c)) {
        return (int)c - 65;
    } else if (isdigit(c)) {
        return (int)c - 48;
    } else {
        return -1;
    }
}

// Function to print the ASCII art
void print_ascii_art(char *text) {
    int i, j, ascii_value;

    for (i = 0; i < strlen(text); i++) {
        ascii_value = char_to_ascii(text[i]);

        if (ascii_value!= -1) {
            for (j = 0; j < 8; j++) {
                printf("%c", (char)(48 + ascii_value * 8 + j));
            }
        } else {
            printf(" ");
        }
    }
}

int main() {
    char text[MAX_LINE_LENGTH];

    // Get input from user
    printf("Enter text to convert to ASCII art: ");
    fgets(text, MAX_LINE_LENGTH, stdin);

    // Remove newline character from input
    text[strcspn(text, "\n")] = '\0';

    // Convert input to uppercase
    for (int i = 0; i < strlen(text); i++) {
        text[i] = toupper(text[i]);
    }

    // Print ASCII art
    printf("\n");
    print_ascii_art(text);

    return 0;
}