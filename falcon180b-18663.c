//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 10
#define MAX_CODE_WIDTH 100

// Morse code dictionary
struct {
    char code[MAX_CODE_LENGTH];
    int length;
} morse_codes[] = {
    {"A", 1},
    {"B", 2},
    {"C", 3},
    {"D", 4},
    {"E", 5},
    {"F", 6},
    {"G", 7},
    {"H", 8},
    {"I", 2},
    {"J", 3},
    {"K", 5},
    {"L", 4},
    {"M", 2},
    {"N", 6},
    {"O", 3},
    {"P", 5},
    {"Q", 8},
    {"R", 3},
    {"S", 3},
    {"T", 1},
    {"U", 4},
    {"V", 6},
    {"W", 9},
    {"X", 6},
    {"Y", 3},
    {"Z", 7},
    {"0", 5},
    {"1", 2},
    {"2", 5},
    {"3", 5},
    {"4", 4},
    {"5", 4},
    {"6", 6},
    {"7", 3},
    {"8", 3},
    {"9", 5},
    {".", 1},
    {"-", 3},
    {" ", 1}
};

int main() {
    char input[MAX_CODE_WIDTH];
    char output[MAX_CODE_WIDTH];
    int i, j, k;

    // Prompt user for input
    printf("Enter the text to convert to Morse code: ");
    fgets(input, MAX_CODE_WIDTH, stdin);

    // Convert input to uppercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = toupper(input[i]);
    }

    // Remove spaces and punctuation
    for (i = 0, j = 0; input[i]!= '\0'; i++) {
        if (isalpha(input[i])) {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';

    // Convert to Morse code
    for (i = 0; output[i]!= '\0'; i++) {
        for (j = 0; morse_codes[j].code[0]!= '\0'; j++) {
            if (morse_codes[j].code[0] == output[i]) {
                for (k = 0; morse_codes[j].code[k]!= '\0'; k++) {
                    printf("%c", morse_codes[j].code[k]);
                }
                printf(" ");
                break;
            }
        }
    }

    return 0;
}