//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int checkLength(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasLowerCase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasDigit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasSpecialCharacter(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+<>?{}[]|~`:;\"',.";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int isSequential(const char *password) {
    for (int i = 0; i < strlen(password) - 2; i++) {
        if ((password[i] + 1 == password[i + 1]) && (password[i + 1] + 1 == password[i + 2])) {
            return 1;
        }
    }
    return 0;
}

int passwordStrength(const char *password) {
    int strength = 0;
    if (checkLength(password)) {
        strength++;
    }
    if (hasUpperCase(password)) {
        strength++;
    }
    if (hasLowerCase(password)) {
        strength++;
    }
    if (hasDigit(password)) {
        strength++;
    }
    if (hasSpecialCharacter(password)) {
        strength++;
    }
    if (isSequential(password)) {
        strength--;
    }
    return strength;
}

void evaluatePasswordStrength(const char *password) {
    int strength = passwordStrength(password);
    printf("Password: %s\n", password);
    if (strength < 2) {
        printf("Weak Password\n");
    } else if (strength == 2 || strength == 3) {
        printf("Moderate Password\n");
    } else {
        printf("Strong Password\n");
    }
}

int main() {
    char password[256];

    printf("Enter password (8-20 characters): ");
    if (fgets(password, sizeof(password), stdin) != NULL) {
        password[strcspn(password, "\n")] = '\0'; // Remove newline character

        evaluatePasswordStrength(password);
    } else {
        printf("Error reading password.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}