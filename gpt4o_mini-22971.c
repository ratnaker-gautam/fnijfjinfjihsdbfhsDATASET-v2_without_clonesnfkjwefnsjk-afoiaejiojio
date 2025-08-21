//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

void translateToAlien(char *input, char *output) {
    int i, j = 0;
    
    for (i = 0; input[i] != '\0'; i++) {
        char ch = input[i];

        // Translate vowels to alien symbols
        switch(ch) {
            case 'a':
                output[j++] = '@';
                break;
            case 'e':
                output[j++] = '3';
                break;
            case 'i':
                output[j++] = '!';
                break;
            case 'o':
                output[j++] = '0';
                break;
            case 'u':
                output[j++] = '#';
                break;
            case 'A':
                output[j++] = '*';
                break;
            case 'E':
                output[j++] = '€';
                break;
            case 'I':
                output[j++] = '1';
                break;
            case 'O':
                output[j++] = 'O';
                break;
            case 'U':
                output[j++] = 'µ';
                break;
            default:
                // Shift consonants by +1, wrap around 'z' to 'b'
                if ((ch >= 'b' && ch <= 'y') || (ch >= 'B' && ch <= 'Y')) {
                    output[j++] = ch + 1;
                } else if (ch == 'z') {
                    output[j++] = 'b';
                } else if (ch == 'Z') {
                    output[j++] = 'B';
                } else {
                    // Non-alphabet characters remain unchanged
                    output[j++] = ch;
                }
                break;
        }
    }
    output[j] = '\0'; // Null terminate the output string
}

int main() {
    char input[256];
    char output[256];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a string in English (max 255 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character at end of input.
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }

    translateToAlien(input, output);
    printf("Translated to Alien Language: %s\n", output);

    return 0;
}