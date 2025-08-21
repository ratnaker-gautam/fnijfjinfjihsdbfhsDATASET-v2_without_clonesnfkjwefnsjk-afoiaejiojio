//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: secure
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_UPPER 1
#define MIN_LOWER 1
#define MIN_DIGITS 1
#define MIN_SPECIAL 1

const char *special_characters = "!@#$%^&*()-_=+[]{}|;:,.<>?";

void checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int upper_count = 0, lower_count = 0, digit_count = 0, special_count = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper_count++;
        } else if (islower(password[i])) {
            lower_count++;
        } else if (isdigit(password[i])) {
            digit_count++;
        } else if (strchr(special_characters, password[i]) != NULL) {
            special_count++;
        }
    }

    printf("Password Strength Assessment:\n");
    printf("Length: %d (Minimum required: %d)\n", length, MIN_LENGTH);
    printf("Uppercase letters: %d (Minimum required: %d)\n", upper_count, MIN_UPPER);
    printf("Lowercase letters: %d (Minimum required: %d)\n", lower_count, MIN_LOWER);
    printf("Digits: %d (Minimum required: %d)\n", digit_count, MIN_DIGITS);
    printf("Special characters: %d (Minimum required: %d)\n", special_count, MIN_SPECIAL);

    if (length >= MIN_LENGTH && upper_count >= MIN_UPPER && 
        lower_count >= MIN_LOWER && digit_count >= MIN_DIGITS && 
        special_count >= MIN_SPECIAL) {
        printf("Result: Password is strong!\n");
    } else {
        printf("Result: Password is weak. Please strengthen your password.\n");
    }
}

int main() {
    char password[256];

    printf("Enter your password: ");
    if (fgets(password, sizeof(password), stdin) != NULL) {
        // Remove newline character if present
        password[strcspn(password, "\n")] = 0;
        
        checkPasswordStrength(password);
    } else {
        printf("Error reading password. Please try again.\n");
        return 1;
    }

    return 0;
}