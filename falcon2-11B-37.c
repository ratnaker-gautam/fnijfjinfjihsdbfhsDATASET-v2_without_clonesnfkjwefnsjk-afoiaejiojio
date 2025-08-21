//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: genius
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to check for spelling errors in a string
int check_spelling(char* str) {
    // Declare a flag to indicate if a spelling error was found
    int spelling_error = 0;

    // Convert the string to lowercase for case-insensitive comparison
    char lowercase_str[strlen(str) + 1];
    for (int i = 0; i < strlen(str); i++) {
        lowercase_str[i] = tolower(str[i]);
    }
    lowercase_str[strlen(str)] = '\0';

    // Iterate through the string and check for spelling errors
    for (int i = 0; i < strlen(str); i++) {
        // Check if the current character is a vowel
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u' ||
            (str[i] == 'A' && str[i] == 'E' && str[i] == 'I' && str[i] == 'O' && str[i] == 'U')) {
            // If the current character is a vowel, check for spelling errors in the next characters
            for (int j = i + 1; j < strlen(str); j++) {
                // Check if the next character is a consonant
                if (!isalpha(str[j]) ||!islower(str[j])) {
                    // If the next character is not a consonant, a spelling error has been found
                    spelling_error = 1;
                    break;
                }
            }
            if (spelling_error) {
                // If a spelling error has been found, return 1
                return 1;
            }
        }
    }

    // If no spelling errors were found, return 0
    return 0;
}

int main() {
    char str[100];
    printf("Enter a sentence: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove the newline character from the input string
    int result = check_spelling(str);

    // If a spelling error was found, print an error message
    if (result) {
        printf("Error: Spelling error found\n");
    } else {
        printf("No spelling errors found\n");
    }

    return 0;
}