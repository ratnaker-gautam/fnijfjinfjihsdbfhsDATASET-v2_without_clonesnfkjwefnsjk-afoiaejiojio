//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5
#define LOWERCASE 'a'
#define UPPERCASE 'Z'
#define NUMBERS '9'
#define SPECIAL_SYMBOLS "!@#$%^&*()_+-=[]{}|;:,.<>?/~`"

void generate_password(char *password) {
    const char *characters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    size_t num_special_symbols = strlen(SPECIAL_SYMBOLS);

    // Use current time seed for randomness
    srand((unsigned int)time(NULL));

    // Inserting characters - at least one special, one upper and one lower
    password[0] = 'a' + (rand() % 26); // Lowercase
    password[1] = 'A' + (rand() % 26); // Uppercase
    password[2] = '0' + (rand() % 10); // Digit
    password[3] = SPECIAL_SYMBOLS[rand() % num_special_symbols]; // Special symbol

    // Fill the remaining characters randomly from all characters
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = characters[rand() % strlen(characters)];
    }

    // Shuffle the password for better randomness
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Adding null terminator
    password[PASSWORD_LENGTH] = '\0';
}

void generate_passwords(int num_passwords) {
    for (int i = 0; i < num_passwords; i++) {
        char password[PASSWORD_LENGTH + 1];
        generate_password(password);
        printf("Generated Password %d: %s\n", i + 1, password);
    }
}

int main() {
    printf("Welcome to the Visionary Secure Password Generator!\n");
    printf("Your safe house of passwords is about to be constructed...\n");
    
    generate_passwords(NUM_PASSWORDS);
    
    printf("Remember, a strong password is a fortress!\n");
    return 0;
}