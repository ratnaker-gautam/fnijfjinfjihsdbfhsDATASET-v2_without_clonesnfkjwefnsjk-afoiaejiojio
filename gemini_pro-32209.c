//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main() {
    char input[MAX_LINE_LENGTH];
    char output[MAX_LINE_LENGTH];
    int i, j;

    // Get the input from the user.
    printf("Enter your text: ");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Convert the input to lowercase.
    for (i = 0; i < strlen(input); i++) {
        input[i] = tolower(input[i]);
    }

    // Remove all the spaces from the input.
    j = 0;
    for (i = 0; i < strlen(input); i++) {
        if (input[i] != ' ') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';

    // Convert the output to leetspeak.
    for (i = 0; i < strlen(output); i++) {
        switch (output[i]) {
            case 'a':
                output[i] = '4';
                break;
            case 'b':
                output[i] = '8';
                break;
            case 'e':
                output[i] = '3';
                break;
            case 'i':
                output[i] = '1';
                break;
            case 'l':
                output[i] = '1';
                break;
            case 'o':
                output[i] = '0';
                break;
            case 's':
                output[i] = '5';
                break;
            case 't':
                output[i] = '7';
                break;
            case 'z':
                output[i] = '2';
                break;
        }
    }

    // Print the output.
    printf("Your text in leetspeak: %s\n", output);

    return 0;
}