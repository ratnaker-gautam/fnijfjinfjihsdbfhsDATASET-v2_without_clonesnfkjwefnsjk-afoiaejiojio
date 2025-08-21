//Code Llama-13B DATASET v1.0 Category: Browser Plugin ; Style: peaceful
/*
 * Unique C Browser Plugin Example Program in a Peaceful Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is a vowel
int is_vowel(char ch) {
    char vowels[] = "aeiou";
    for (int i = 0; i < strlen(vowels); i++) {
        if (ch == vowels[i]) {
            return 1;
        }
    }
    return 0;
}

// Function to convert a character to its corresponding peaceful character
char peaceful_char(char ch) {
    switch (ch) {
        case 'a':
            return 'A';
        case 'e':
            return 'E';
        case 'i':
            return 'I';
        case 'o':
            return 'O';
        case 'u':
            return 'U';
        default:
            return ch;
    }
}

// Function to convert a string to its corresponding peaceful string
void peaceful_string(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        if (is_vowel(str[i])) {
            str[i] = peaceful_char(str[i]);
        }
    }
}

// Function to check if a string is a peaceful string
int is_peaceful_string(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        if (!is_vowel(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Main function
int main() {
    // Get input string
    char str[100];
    printf("Enter a string: ");
    fgets(str, 100, stdin);

    // Convert string to peaceful string
    peaceful_string(str);

    // Check if string is peaceful
    if (is_peaceful_string(str)) {
        printf("Peaceful String: %s\n", str);
    } else {
        printf("Not a peaceful string.\n");
    }

    return 0;
}