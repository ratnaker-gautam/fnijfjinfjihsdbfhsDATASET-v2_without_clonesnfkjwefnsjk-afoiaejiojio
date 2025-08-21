//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the character sets for password generation
char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char digits[] = "0123456789";
char symbols[] = "!@#$%^&*()_+=-`~";

// Function to generate a random integer between min and max
int random_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random character from a given character set
char random_char(char *charset) {
    return charset[random_int(0, strlen(charset) - 1)];
}

// Function to generate a random password of a given length
char *generate_password(int length) {
    char *password = malloc(length + 1);
    if (!password) {
        return NULL;
    }

    for (int i = 0; i < length; i++) {
        // Determine the character set to use for this character
        int charset_index = random_int(0, 3);
        char *charset;
        switch (charset_index) {
            case 0:
                charset = lowercase;
                break;
            case 1:
                charset = uppercase;
                break;
            case 2:
                charset = digits;
                break;
            case 3:
                charset = symbols;
                break;
        }

        // Generate a random character from the selected character set
        password[i] = random_char(charset);
    }

    // Terminate the password with a null character
    password[length] = '\0';

    return password;
}

// Function to test the password generator
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a few passwords of different lengths
    char *password1 = generate_password(8);
    char *password2 = generate_password(12);
    char *password3 = generate_password(16);

    // Print the generated passwords
    printf("Password 1: %s\n", password1);
    printf("Password 2: %s\n", password2);
    printf("Password 3: %s\n", password3);

    // Free the allocated memory
    free(password1);
    free(password2);
    free(password3);

    return 0;
}