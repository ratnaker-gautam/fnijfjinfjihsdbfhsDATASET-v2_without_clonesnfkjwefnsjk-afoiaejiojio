//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Character sets for generating passwords
const char LOWERCASE[] = "abcdefghijklmnopqrstuvwxyz";
const char UPPERCASE[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char DIGITS[] = "0123456789";
const char SPECIAL[] = "!@#$%^&*()-_=+[]{};:,.<>?|";

void generate_random_password(char *password, size_t length) {
    const char *char_set = LOWERCASE;
    size_t char_set_size = strlen(LOWERCASE);

    // Ensure at least one of each character type is included
    password[0] = LOWERCASE[rand() % strlen(LOWERCASE)];
    password[1] = UPPERCASE[rand() % strlen(UPPERCASE)];
    password[2] = DIGITS[rand() % strlen(DIGITS)];
    password[3] = SPECIAL[rand() % strlen(SPECIAL)];

    // Fill the rest of the password length
    for (size_t i = 4; i < length; i++) {
        int random_choice = rand() % 4;
        if (random_choice == 0) {
            password[i] = LOWERCASE[rand() % strlen(LOWERCASE)];
        } else if (random_choice == 1) {
            password[i] = UPPERCASE[rand() % strlen(UPPERCASE)];
        } else if (random_choice == 2) {
            password[i] = DIGITS[rand() % strlen(DIGITS)];
        } else {
            password[i] = SPECIAL[rand() % strlen(SPECIAL)];
        }
    }

    // Shuffle the resulting password to distribute character types
    for (size_t i = 0; i < length; i++) {
        size_t j = rand() % length;
        char tmp = password[i];
        password[i] = password[j];
        password[j] = tmp;
    }

    // Null-terminate the string
    password[length] = '\0';
}

void generate_multiple_passwords(int num_passwords) {
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator
    printf("Generated Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        generate_random_password(password, PASSWORD_LENGTH);
        printf("%d: %s\n", i + 1, password);
    }
}

int main() {
    // Seed the random number generator
    srand((unsigned)time(NULL));

    printf("Welcome to the Secure Password Generator!\n");
    
    // Generate passwords
    generate_multiple_passwords(NUM_PASSWORDS);

    return 0;
}