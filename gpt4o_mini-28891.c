//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 16 // Desired password length
#define NUM_UPPER_CASE 3    // Number of uppercase letters
#define NUM_LOWER_CASE 5    // Number of lowercase letters
#define NUM_DIGITS 4        // Number of digits
#define NUM_SPECIAL_CHARS 4 // Number of special characters

const char *UPPER_CASE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *LOWER_CASE = "abcdefghijklmnopqrstuvwxyz";
const char *DIGITS = "0123456789";
const char *SPECIAL_CHARS = "!@#$%^&*()-_=+[]{};:,.<>?/|";

void generate_random_characters(char *password, int count, const char *charset) {
    int charset_length = strlen(charset);
    for (int i = 0; i < count; i++) {
        password[i] = charset[rand() % charset_length];
    }
}

void shuffle_password(char *password) {
    int n = PASSWORD_LENGTH;
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        // Swap characters
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
}

void generate_password() {
    char password[PASSWORD_LENGTH + 1]; // +1 for null terminator
    memset(password, 0, sizeof(password)); // Initialize to zero

    // Generate character segments
    generate_random_characters(password, NUM_UPPER_CASE, UPPER_CASE);
    generate_random_characters(password + NUM_UPPER_CASE, NUM_LOWER_CASE, LOWER_CASE);
    generate_random_characters(password + NUM_UPPER_CASE + NUM_LOWER_CASE, NUM_DIGITS, DIGITS);
    generate_random_characters(password + NUM_UPPER_CASE + NUM_LOWER_CASE + NUM_DIGITS, NUM_SPECIAL_CHARS, SPECIAL_CHARS);

    // Shuffle the password to randomize character positions
    shuffle_password(password);

    // Print the generated password
    printf("Generated Password: %s\n", password);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Secure Password Generator!\n");
    printf("Generating a secure password of length %d...\n", PASSWORD_LENGTH);
    
    generate_password();

    return 0;
}