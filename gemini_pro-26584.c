//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the character sets for password generation
#define LOWER_CHARSET "abcdefghijklmnopqrstuvwxyz"  // Lowercase characters
#define UPPER_CHARSET "ABCDEFGHIJKLMNOPQRSTUVWXYZ"  // Uppercase characters
#define NUMERIC_CHARSET "0123456789"                 // Numeric characters
#define SYMBOL_CHARSET "!@#$%^&*()_-=+~"             // Special characters

// Function to generate a random password
char* generate_password(int length, int min_lower, int min_upper, int min_numeric, int min_symbol) {
    // Initialize the random number generator
    srand(time(NULL));

    // Allocate memory for the password
    char* password = malloc(length + 1);  // Include space for the null-terminator

    // Generate the password
    int i = 0;
    while (i < length) {
        // Determine the character set to use
        int charset_idx = rand() % 4;
        char* charset = NULL;
        switch (charset_idx) {
            case 0: charset = LOWER_CHARSET; break;
            case 1: charset = UPPER_CHARSET; break;
            case 2: charset = NUMERIC_CHARSET; break;
            case 3: charset = SYMBOL_CHARSET; break;
        }

        // Generate a random character from the selected character set
        int char_idx = rand() % strlen(charset);
        char c = charset[char_idx];

        // Check if the character meets the minimum requirements
        int lower_count = 0, upper_count = 0, numeric_count = 0, symbol_count = 0;
        for (int j = 0; j < i; j++) {
            if (password[j] >= 'a' && password[j] <= 'z') lower_count++;
            else if (password[j] >= 'A' && password[j] <= 'Z') upper_count++;
            else if (password[j] >= '0' && password[j] <= '9') numeric_count++;
            else if (strchr(SYMBOL_CHARSET, password[j]) != NULL) symbol_count++;
        }
        if ((lower_count >= min_lower && charset == LOWER_CHARSET) ||
            (upper_count >= min_upper && charset == UPPER_CHARSET) ||
            (numeric_count >= min_numeric && charset == NUMERIC_CHARSET) ||
            (symbol_count >= min_symbol && charset == SYMBOL_CHARSET)) {
            password[i++] = c;
        }
    }

    // Null-terminate the password
    password[length] = '\0';

    // Return the generated password
    return password;
}

// Function to test the password generator
int main() {
    // Define the password requirements
    int length = 16;  // Password length
    int min_lower = 2;  // Minimum number of lowercase characters
    int min_upper = 2;  // Minimum number of uppercase characters
    int min_numeric = 1;  // Minimum number of numeric characters
    int min_symbol = 1;  // Minimum number of special characters

    // Generate a random password
    char* password = generate_password(length, min_lower, min_upper, min_numeric, min_symbol);

    // Print the generated password
    printf("Generated password: %s\n", password);

    // Free the allocated memory
    free(password);

    return 0;
}