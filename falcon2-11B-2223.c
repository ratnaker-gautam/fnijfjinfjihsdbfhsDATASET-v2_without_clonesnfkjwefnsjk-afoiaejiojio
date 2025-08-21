//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: shocked
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to check for spelling mistakes in a given string
void spellCheck(char *str) {
    int len = strlen(str);
    int i;

    // Iterate through each character in the string
    for (i = 0; i < len; i++) {
        // Check if the character is an alphabet
        if (isalpha(str[i])) {
            // Check if the character is uppercase
            if (isupper(str[i])) {
                // If so, check if it's a valid uppercase character
                if (str[i] >= 'A' && str[i] <= 'Z') {
                    // If so, continue to the next character
                } else {
                    // If not, print an error message and exit the program
                    printf("Error: Invalid uppercase character\n");
                    exit(0);
                }
            } else {
                // If the character is lowercase, check if it's a valid lowercase character
                if (str[i] >= 'a' && str[i] <= 'z') {
                    // If so, continue to the next character
                } else {
                    // If not, print an error message and exit the program
                    printf("Error: Invalid lowercase character\n");
                    exit(0);
                }
            }
        } else {
            // If the character is not an alphabet, check if it's a valid punctuation mark
            if (isalnum(str[i]) || ispunct(str[i])) {
                // If so, continue to the next character
            } else {
                // If not, print an error message and exit the program
                printf("Error: Invalid character\n");
                exit(0);
            }
        }
    }

    // If no errors were found, print a success message
    printf("No spelling mistakes found in the string\n");
}

int main() {
    char str[100];
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Remove any trailing newline character from the input string
    str[strcspn(str, "\n")] = '\0';

    spellCheck(str);

    return 0;
}