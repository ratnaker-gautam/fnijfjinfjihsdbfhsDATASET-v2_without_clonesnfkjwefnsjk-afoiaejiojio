//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to convert a character to Morse code
void char_to_morse(char c, char *morse_code) {
    if (isalpha(c)) {
        if (isupper(c)) {
            strcpy(morse_code, "MORSE_CODE_FOR_UPPERCASE_LETTER");
        } else {
            strcpy(morse_code, "MORSE_CODE_FOR_LOWERCASE_LETTER");
        }
    } else if (isdigit(c)) {
        strcpy(morse_code, "MORSE_CODE_FOR_DIGIT");
    } else {
        strcpy(morse_code, "MORSE_CODE_FOR_SPECIAL_CHARACTER");
    }
}

// Function to convert a string to Morse code
void string_to_morse(char *text, char *morse_code) {
    int i = 0;
    int j = 0;
    while (text[i]!= '\0') {
        char_to_morse(text[i], &morse_code[j]);
        j += strlen(morse_code);
        i++;
    }
    morse_code[j] = '\0';
}

// Function to print Morse code
void print_morse(char *morse_code) {
    int i = 0;
    while (morse_code[i]!= '\0') {
        printf("%s ", morse_code[i]);
        i++;
    }
}

int main() {
    char text[200];
    char morse_code[400];

    printf("Enter a string to convert to Morse code: ");
    fgets(text, 200, stdin);

    string_to_morse(text, morse_code);

    printf("Morse code: ");
    print_morse(morse_code);

    return 0;
}