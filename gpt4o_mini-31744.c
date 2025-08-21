//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 12
#define NUM_SYMBOLS 10
#define NUM_DIGITS 10
#define NUM_UPPERCASE 26
#define NUM_LOWERCASE 26

// Function declarations
void generate_password(char *password);
void add_random_char(char *password, int *index, const char *charset);
void shuffle_password(char *password);
void display_password(const char *password);

int main() {
    srand(time(NULL)); // Seed the random number generator

    char password[PASSWORD_LENGTH + 1];
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the password string

    generate_password(password);
    display_password(password);

    return 0;
}

// Function to generate a random password
void generate_password(char *password) {
    int index = 0;

    // Character sets
    const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = "0123456789";
    const char *symbols = "!@#$%^&*()";

    // Ensure the password contains at least one character from each set
    add_random_char(password, &index, lowercase);
    add_random_char(password, &index, uppercase);
    add_random_char(password, &index, digits);
    add_random_char(password, &index, symbols);

    // Fill the rest of the password with random characters from all sets
    const char *all_characters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()";
    for (; index < PASSWORD_LENGTH; index++) {
        add_random_char(password, &index, all_characters);
    }

    // Shuffle the password to ensure randomness
    shuffle_password(password);
}

// Function to add a random character from a given set
void add_random_char(char *password, int *index, const char *charset) {
    int char_index = rand() % strlen(charset);
    password[*index] = charset[char_index];
    (*index)++;
}

// Function to shuffle the password characters randomly
void shuffle_password(char *password) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        // Swap the characters
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
}

// Function to display the generated password
void display_password(const char *password) {
    printf("Generated Secure Password: %s\n", password);
}