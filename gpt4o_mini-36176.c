//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int checkLength(char *password);
int hasUppercase(char *password);
int hasLowercase(char *password);
int hasDigit(char *password);
int hasSpecialChar(char *password);
void evaluatePasswordStrength(char *password);


int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter a password for strength checking: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character

    evaluatePasswordStrength(password);

    return 0;
}

// Function to check the length of the password
int checkLength(char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

// Function to check for uppercase letters
int hasUppercase(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for lowercase letters
int hasLowercase(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for digits
int hasDigit(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for special characters
int hasSpecialChar(char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:',.<>?/";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(specialChars, password[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Function to evaluate and print password strength
void evaluatePasswordStrength(char *password) {
    int lengthValid = checkLength(password);
    int hasUpper = hasUppercase(password);
    int hasLower = hasLowercase(password);
    int hasDigitVal = hasDigit(password);
    int hasSpecial = hasSpecialChar(password);

    int strengthCriteria = lengthValid + hasUpper + hasLower + hasDigitVal + hasSpecial;

    printf("Password Strength Evaluation:\n");
    printf("- Length valid: %s\n", lengthValid ? "Yes" : "No");
    printf("- Uppercase letter present: %s\n", hasUpper ? "Yes" : "No");
    printf("- Lowercase letter present: %s\n", hasLower ? "Yes" : "No");
    printf("- Digit present: %s\n", hasDigitVal ? "Yes" : "No");
    printf("- Special character present: %s\n", hasSpecial ? "Yes" : "No");

    if (strengthCriteria == 5) {
        printf("Your password is very strong!\n");
    } else if (strengthCriteria == 4) {
        printf("Your password is strong.\n");
    } else if (strengthCriteria == 3) {
        printf("Your password is moderate.\n");
    } else {
        printf("Your password is weak. Please consider improving it.\n");
    }
}