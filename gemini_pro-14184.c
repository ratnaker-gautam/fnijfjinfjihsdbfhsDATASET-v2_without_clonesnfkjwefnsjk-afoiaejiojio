//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the character sets for the password
char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char digits[] = "0123456789";
char symbols[] = "!@#$%^&*()_+=-`~";

// Generate a random number between min and max (inclusive)
int random_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Generate a random character from a string
char random_char(char *str) {
    return str[random_range(0, strlen(str) - 1)];
}

// Generate a random password of length n
char *generate_password(int n) {
    // Allocate memory for the password
    char *password = malloc(n + 1);
    if (password == NULL) {
        return NULL;
    }

    // Initialize the password to all lowercase characters
    for (int i = 0; i < n; i++) {
        password[i] = random_char(lowercase);
    }

    // Randomly replace some characters with uppercase, digits, and symbols
    for (int i = 0; i < n; i++) {
        int r = random_range(0, 3);
        switch (r) {
            case 0:
                password[i] = random_char(uppercase);
                break;
            case 1:
                password[i] = random_char(digits);
                break;
            case 2:
                password[i] = random_char(symbols);
                break;
        }
    }

    // Terminate the password with a null character
    password[n] = '\0';

    // Return the password
    return password;
}

// Print the password to the console
void print_password(char *password) {
    printf("Your password is: %s\n", password);
}

// Free the memory allocated for the password
void free_password(char *password) {
    free(password);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random password of length 16
    char *password = generate_password(16);

    // Print the password to the console
    print_password(password);

    // Free the memory allocated for the password
    free_password(password);

    return 0;
}