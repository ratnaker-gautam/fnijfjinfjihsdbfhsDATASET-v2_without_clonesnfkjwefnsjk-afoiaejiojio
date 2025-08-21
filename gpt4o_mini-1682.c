//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants for password generation
#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 16
#define NUM_PASSWORDS 5

// Function prototypes
void generate_password(char *password, int length);
void add_special_characters(char *password);
void add_numbers(char *password);
void add_uppercase_letters(char *password);
void add_lowercase_letters(char *password);
void shuffle_string(char *str);
int is_secure_password(const char *password);
void print_passwords(const char passwords[][MAX_PASSWORD_LENGTH + 1], int count);


// Function to generate a secure password
void generate_password(char *password, int length) {
    // Ensure we don’t exceed max password length
    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        fprintf(stderr, "Password length should be between %d and %d.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        exit(EXIT_FAILURE);
    }

    // Initialize password with a mix of character types
    add_lowercase_letters(password);
    add_uppercase_letters(password);
    add_numbers(password);
    add_special_characters(password);

    // Fill the remaining length with random characters
    for (int i = 0; i < length - 4; ++i) {
        password[i + 4] = ' ' + (rand() % 95); // ASCII characters 32 to 126
    }

    // Null-terminate the password
    password[length] = '\0';

    // Shuffle the password to ensure randomness
    shuffle_string(password);
}

// Function to add special characters to the password
void add_special_characters(char *password) {
    const char special_chars[] = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/~`";
    password[0] = special_chars[rand() % strlen(special_chars)];
}

// Function to add numbers to the password
void add_numbers(char *password) {
    password[1] = '0' + (rand() % 10);
}

// Function to add uppercase letters to the password
void add_uppercase_letters(char *password) {
    password[2] = 'A' + (rand() % 26);
}

// Function to add lowercase letters to the password
void add_lowercase_letters(char *password) {
    password[3] = 'a' + (rand() % 26);
}

// Function to shuffle the characters in a string
void shuffle_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n - 1; i++) {
        int j = i + rand() / (RAND_MAX / (n - i + 1) + 1);
        char temp = str[j];
        str[j] = str[i];
        str[i] = temp;
    }
}

// Function to check if the password meets security criteria
int is_secure_password(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    const char special_chars[] = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/~`";
    
    for (int i = 0; password[i] != '\0'; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') has_upper = 1;
        if (password[i] >= 'a' && password[i] <= 'z') has_lower = 1;
        if (password[i] >= '0' && password[i] <= '9') has_digit = 1;
        if (strchr(special_chars, password[i]) != NULL) has_special = 1;
    }

    return has_upper && has_lower && has_digit && has_special;
}

// Function to print generated passwords
void print_passwords(const char passwords[][MAX_PASSWORD_LENGTH + 1], int count) {
    printf("Generated Passwords:\n");
    for (int i = 0; i < count; ++i) {
        printf("%s\n", passwords[i]);
    }
}

int main() {
    // Seed random number generation
    srand((unsigned int)time(NULL));

    char passwords[NUM_PASSWORDS][MAX_PASSWORD_LENGTH + 1];

    // Generate specified number of passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        int length = MIN_PASSWORD_LENGTH + (rand() % (MAX_PASSWORD_LENGTH - MIN_PASSWORD_LENGTH + 1));
        generate_password(passwords[i], length);

        // Ensure the password is secure
        while (!is_secure_password(passwords[i])) {
            generate_password(passwords[i], length);
        }
    }

    // Print the generated secure passwords
    print_passwords(passwords, NUM_PASSWORDS);
    
    return 0;
}