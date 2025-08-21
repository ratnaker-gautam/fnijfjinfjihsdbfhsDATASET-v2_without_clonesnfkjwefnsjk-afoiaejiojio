//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MIN_PASS_LEN 8
#define MAX_PASS_LEN 32

// Array of lowercase characters
char lowercase_chars[] = "abcdefghijklmnopqrstuvwxyz";

// Array of uppercase characters
char uppercase_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// Array of numeric characters
char numeric_chars[] = "0123456789";

// Array of special characters
char special_chars[] = "!@#$%^&*()-_=+";

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random character from a string
char rand_char(char *str) {
    return str[rand() % strlen(str)];
}

// Function to generate a random password
char *generate_password(int length) {
    // Check if length is valid
    if (length < MIN_PASS_LEN || length > MAX_PASS_LEN) {
        return NULL;
    }

    // Allocate memory for the password
    char *password = malloc(length + 1);
    if (password == NULL) {
        return NULL;
    }

    // Initialize the password to all lowercase characters
    memset(password, 'a', length);
    password[length] = '\0';

    // Generate a random character for each position in the password
    for (int i = 0; i < length; i++) {
        // Choose a random character type (lowercase, uppercase, numeric, special)
        int char_type = rand_range(0, 3);

        // Generate a random character of the chosen type
        switch (char_type) {
            case 0:
                password[i] = rand_char(lowercase_chars);
                break;
            case 1:
                password[i] = rand_char(uppercase_chars);
                break;
            case 2:
                password[i] = rand_char(numeric_chars);
                break;
            case 3:
                password[i] = rand_char(special_chars);
                break;
        }
    }

    // Return the generated password
    return password;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random password of length 16
    char *password = generate_password(16);

    // Print the generated password
    printf("Generated password: %s\n", password);

    // Free the memory allocated for the password
    free(password);

    return 0;
}