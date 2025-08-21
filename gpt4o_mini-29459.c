//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 16
#define NUM_SPECIAL_CHARS 10
#define NUM_DIGITS 10
#define NUM_UPPERCASE 26
#define NUM_LOWERCASE 26

// Function prototypes
void generate_password(char *password);
void shuffle_password(char *password);
void add_special_chars(char *password);
void add_digits(char *password);
void add_uppercase_chars(char *password);
void add_lowercase_chars(char *password);
void print_password(char *password);

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Allocate memory for the password
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator
    memset(password, 0, sizeof(password)); // Initialize the password array with zeros

    // Generate the password
    generate_password(password);
    
    // Print the generated password
    print_password(password);
    
    return 0;
}

// Function to generate a random password
void generate_password(char *password) {
    add_lowercase_chars(password);
    add_uppercase_chars(password);
    add_digits(password);
    add_special_chars(password);
    
    // Shuffle the password to randomize the character order
    shuffle_password(password);
}

// Function to shuffle the characters in the password
void shuffle_password(char *password) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int random_index = rand() % PASSWORD_LENGTH;
        // Swap characters at index i and random_index
        char temp = password[i];
        password[i] = password[random_index];
        password[random_index] = temp;
    }
}

// Function to add special characters to the password
void add_special_chars(char *password) {
    const char special_chars[NUM_SPECIAL_CHARS] = {'@', '#', '$', '%', '^', '&', '*', '(', ')', '!'};
    for (int i = 0; i < 2; i++) { // Adding 2 special characters
        password[i] = special_chars[rand() % NUM_SPECIAL_CHARS];
    }
}

// Function to add digits to the password
void add_digits(char *password) {
    for (int i = 2; i < 5; i++) { // Adding 3 digits
        password[i] = '0' + (rand() % 10);
    }
}

// Function to add uppercase characters to the password
void add_uppercase_chars(char *password) {
    for (int i = 5; i < 9; i++) { // Adding 4 uppercase characters
        password[i] = 'A' + (rand() % NUM_UPPERCASE);
    } 
}

// Function to add lowercase characters to the password
void add_lowercase_chars(char *password) {
    for (int i = 9; i < PASSWORD_LENGTH; i++) { // Adding the remaining characters
        password[i] = 'a' + (rand() % NUM_LOWERCASE);
    }
}

// Function to print the generated password
void print_password(char *password) {
    printf("Generated secure password: %s\n", password);
}