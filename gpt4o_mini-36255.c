//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_OF_PASSWORDS 5

const char special_characters[] = "!@#$%^&*()";
const char uppercase_letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char lowercase_letters[] = "abcdefghijklmnopqrstuvwxyz";
const char digits[] = "0123456789";

// Function Prototypes
void generate_password(char *password);
void shuffle_string(char *str);
void print_passwords(char passwords[NUM_OF_PASSWORDS][PASSWORD_LENGTH + 1]);

int main() {
    char passwords[NUM_OF_PASSWORDS][PASSWORD_LENGTH + 1];
    srand(time(NULL)); // Seed random number generator

    for (int i = 0; i < NUM_OF_PASSWORDS; i++) {
        generate_password(passwords[i]);
    }

    print_passwords(passwords);
    return 0;
}

// Function to generate a secure password
void generate_password(char *password) {
    int i = 0;
    // Include at least one uppercase letter, one lowercase letter, one digit, and one special character
    password[i++] = uppercase_letters[rand() % strlen(uppercase_letters)];
    password[i++] = lowercase_letters[rand() % strlen(lowercase_letters)];
    password[i++] = digits[rand() % strlen(digits)];
    password[i++] = special_characters[rand() % strlen(special_characters)];

    // Fill the rest of the password length with random characters from all categories
    const char all_characters[] = 
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()";
    
    while (i < PASSWORD_LENGTH) {
        password[i++] = all_characters[rand() % strlen(all_characters)];
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string

    // Shuffle the password to avoid predictability
    shuffle_string(password);
}

// Function to shuffle a string
void shuffle_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n - 1; i++) {
        int j = i + rand() % (n - i); // Get a random index from i to n-1
        // Swap characters str[i] and str[j]
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to print generated passwords
void print_passwords(char passwords[NUM_OF_PASSWORDS][PASSWORD_LENGTH + 1]) {
    printf("Generated Secure Passwords:\n");
    for (int i = 0; i < NUM_OF_PASSWORDS; i++) {
        printf("%d: %s\n", i + 1, passwords[i]);
    }
}