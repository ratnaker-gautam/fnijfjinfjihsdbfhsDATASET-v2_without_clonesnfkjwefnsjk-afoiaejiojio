//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: configurable
#include <stdio.h>
#include <string.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define MIN_UPCASE 1
#define MIN_LOWERCASE 1
#define MIN_SPECIAL 1
#define MIN_DIGITS 1

// Function to check the strength of a password
int checkPasswordStrength(char* password) {
    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int special = 0;
    int digits = 0;

    // Check length
    if (length < MIN_LENGTH) {
        return 0;
    }

    // Check uppercase
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase++;
        }
    }
    if (uppercase < MIN_UPCASE) {
        return 0;
    }

    // Check lowercase
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase++;
        }
    }
    if (lowercase < MIN_LOWERCASE) {
        return 0;
    }

    // Check special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special++;
        }
    }
    if (special < MIN_SPECIAL) {
        return 0;
    }

    // Check digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digits++;
        }
    }
    if (digits < MIN_DIGITS) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);

    // Remove trailing newline character
    password[strcspn(password, "\n")] = '\0';

    int strength = checkPasswordStrength(password);

    if (strength == 1) {
        printf("Password strength: Weak\n");
    } else if (strength == 2) {
        printf("Password strength: Medium\n");
    } else if (strength == 3) {
        printf("Password strength: Strong\n");
    }

    return 0;
}