//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: immersive
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 1000
#define MAX_CODE_LENGTH 1000

// Morse code dictionary
char *morse_dict[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..",
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----.", "-----", "----", "....", "...", "-", "-..", ".", "..", "...", "-.", "~", "!", "@", "#", "$", "%", "^", "&", "*", "(", ")", "-", "+", "=", "{", "}", "[", "]", "|", ":", ";", ",", "<", ">", ".", "?", "/", "~", " ", "ABCDEFGHIJKLMNOPQRSTUVWXYZ", "abcdefghijklmnopqrstuvwxyz", "0123456789"
};

int main() {
    char input[MAX_INPUT_LENGTH];
    char code[MAX_CODE_LENGTH];
    int i, j, k;

    // Get input from user
    printf("Enter text to convert to Morse code: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = toupper(input[i]);
    }

    // Convert input to Morse code
    i = 0;
    while (input[i]!= '\0') {
        if (isalpha(input[i])) {
            for (j = 0; morse_dict[j]!= NULL; j++) {
                if (morse_dict[j][0] == input[i]) {
                    strcat(code, morse_dict[j]);
                    break;
                }
            }
        } else if (isdigit(input[i])) {
            strcat(code, "0123456789");
        }
        i++;
    }

    // Print Morse code
    printf("Morse code: %s\n", code);

    return 0;
}