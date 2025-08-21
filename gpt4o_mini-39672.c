//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100
#define ASCII_WIDTH 7

char *ascii_digits[10][ASCII_WIDTH] = {
    {" 000  ", "0   0 ", "0   0 ", "0   0 ", "0   0 ", "0   0 ", " 000  "}, // 0
    {"  1   ", " 11   ", "  1   ", "  1   ", "  1   ", "  1   ", " 111  "}, // 1
    {" 222  ", "    2 ", "    2 ", "  222 ", " 2    ", " 2    ", " 2222 "}, // 2
    {" 333  ", "    3 ", "    3 ", "  333 ", "    3 ", "    3 ", " 333  "}, // 3
    {"   4  ", " 4 4  ", " 4 4  ", " 4444 ", "    4 ", "    4 ", "    4 "}, // 4
    {" 5555 ", " 5    ", " 5    ", " 555  ", "    5 ", "    5 ", " 555  "}, // 5
    {" 666  ", "6     ", "6     ", "6666  ", "6   6 ", "6   6 ", " 666  "}, // 6
    {"77777 ", "    7 ", "   7  ", "  7   ", " 7    ", "7     ", "7     "}, // 7
    {" 888  ", "8   8 ", "8   8 ", " 888  ", "8   8 ", "8   8 ", " 888  "}, // 8
    {" 999  ", "9   9 ", "9   9 ", " 9999 ", "    9 ", "    9 ", " 999  "}  // 9
};

void print_ascii_art(char *input) {
    int length = strlen(input);
    char ascii_output[ASCII_WIDTH][MAX_LEN] = {0};

    for (int i = 0; i < length; i++) {
        if (input[i] >= '0' && input[i] <= '9') {
            int digit = input[i] - '0';
            for (int j = 0; j < ASCII_WIDTH; j++) {
                strcat(ascii_output[j], ascii_digits[digit][j]);
            }
        } else if (input[i] == ' ') {
            for (int j = 0; j < ASCII_WIDTH; j++) {
                strcat(ascii_output[j], "      ");
            }
        } else {
            fprintf(stderr, "Invalid character: %c (only digits and spaces allowed)\n", input[i]);
            return;
        }
    }
    
    // Print the ASCII art line by line
    for (int j = 0; j < ASCII_WIDTH; j++) {
        printf("%s\n", ascii_output[j]);
    }
}

int main() {
    char input[MAX_LEN];

    printf("Enter a string of digits (0-9) and spaces: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    print_ascii_art(input);
    
    return 0;
}