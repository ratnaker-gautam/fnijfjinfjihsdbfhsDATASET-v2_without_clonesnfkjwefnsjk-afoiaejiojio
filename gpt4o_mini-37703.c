//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12 // Set the default password length
#define LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()-_+="

// Function to generate a random password
void generate_password(char *password, int length) {
    const char *char_sets[] = {LOWERCASE, UPPERCASE, DIGITS, SPECIAL_CHARS};
    int char_set_count = sizeof(char_sets) / sizeof(char_sets[0]);
    int i;

    // Ensure the password includes at least one of each character type
    password[0] = LOWERCASE[rand() % strlen(LOWERCASE)];
    password[1] = UPPERCASE[rand() % strlen(UPPERCASE)];
    password[2] = DIGITS[rand() % strlen(DIGITS)];
    password[3] = SPECIAL_CHARS[rand() % strlen(SPECIAL_CHARS)];

    for (i = 4; i < length; i++) {
        const char *set = char_sets[rand() % char_set_count];
        password[i] = set[rand() % strlen(set)];
    }

    // Shuffle the password to prevent a predictable pattern
    for (i = 0; i < length; i++) {
        int j = rand() % length;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
}

// Function to validate if the generated password is secure
int is_secure_password(const char *password) {
    int has_lower = 0, has_upper = 0, has_digit = 0, has_special = 0;
    int length = strlen(password);
    int i;

    for (i = 0; i < length; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            has_lower = 1;
        } else if (password[i] >= 'A' && password[i] <= 'Z') {
            has_upper = 1;
        } else if (password[i] >= '0' && password[i] <= '9') {
            has_digit = 1;
        } else if (strchr(SPECIAL_CHARS, password[i])) {
            has_special = 1;
        }
    }

    return (has_lower && has_upper && has_digit && has_special);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator
    int attempts = 0;

    do {
        generate_password(password, PASSWORD_LENGTH);
        attempts++;
        
        // Display the generated password
        printf("Generated Password (Attempt %d): %s\n", attempts, password);

    } while (!is_secure_password(password)); // Keep attempting until a secure password is found

    printf("Secure Password generated after %d attempts: %s\n", attempts, password);

    return 0;
}