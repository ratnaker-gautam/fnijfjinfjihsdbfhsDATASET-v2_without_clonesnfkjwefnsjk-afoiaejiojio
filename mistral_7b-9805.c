//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: intelligent
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MIN_LENGTH 8
#define PASSWORD_SIZE 256

// List of common weak passwords
const char *weak_passwords[] = {
    "password",
    "123456",
    "qwerty",
    "111111",
    "letmein",
    "admin",
    "welcome",
    "12345678",
    "monkey",
    "football"
};

int password_strength(const char *password) {
    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int digits = 0;
    int special_chars = 0;

    // Check length
    if (length < MIN_LENGTH) {
        return 0;
    }

    // Check for uppercase letters
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) {
            uppercase++;
        }
    }

    // Check for lowercase letters
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) {
            lowercase++;
        }
    }

    // Check for digits
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) {
            digits++;
        }
    }

    // Check for special characters
    for (int i = 0; password[i]; i++) {
        if (!isalnum(password[i])) {
            special_chars++;
        }
    }

    // Calculate score based on the criteria
    int score = length;
    score += uppercase * 4;
    score += lowercase * 4;
    score += digits * 4;
    score += special_chars * 4;

    // Check for weak passwords
    for (int i = 0; i < 11; i++) {
        if (strstr(password, weak_passwords[i]) != NULL) {
            return 0;
        }
    }

    return score;
}

int main(void) {
    char password[PASSWORD_SIZE];
    int strength;

    printf("Enter a password: ");
    fgets(password, PASSWORD_SIZE, stdin);
    password[strcspn(password, "\n")] = '\0';

    strength = password_strength(password);

    if (strength > 0) {
        printf("Password strength: %d\n", strength);
    } else {
        printf("Weak password. Please try again.\n");
    }

    return 0;
}