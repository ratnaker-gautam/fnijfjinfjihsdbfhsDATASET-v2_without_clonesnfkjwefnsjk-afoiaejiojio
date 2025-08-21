//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    int length;
    int hasUpper;
    int hasLower;
    int hasDigit;
    int hasSpecial;
} PasswordStrength;

// Function prototypes
void getPassword(char *password, size_t size);
PasswordStrength evaluatePasswordStrength(const char *password);
void displayStrength(const PasswordStrength *strength);
int isValidPassword(const PasswordStrength *strength);

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];

    printf("Password Strength Checker\n");
    printf("==========================\n");

    getPassword(password, sizeof(password));

    PasswordStrength strength = evaluatePasswordStrength(password);
    displayStrength(&strength);

    if (isValidPassword(&strength)) {
        printf("Password is strong enough!\n");
    } else {
        printf("Password is weak. Please consider strengthening it.\n");
    }

    return 0;
}

void getPassword(char *password, size_t size) {
    printf("Enter your password (8-20 characters): ");
    fgets(password, size, stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character
}

PasswordStrength evaluatePasswordStrength(const char *password) {
    PasswordStrength strength = {0, 0, 0, 0, 0};
    size_t length = strlen(password);
    
    strength.length = length;

    for (size_t i = 0; i < length; i++) {
        if (isupper(password[i])) {
            strength.hasUpper = 1;
        } else if (islower(password[i])) {
            strength.hasLower = 1;
        } else if (isdigit(password[i])) {
            strength.hasDigit = 1;
        } else {
            strength.hasSpecial = 1; // Assuming any non-alphanumeric character is special
        }
    }

    return strength;
}

void displayStrength(const PasswordStrength *strength) {
    printf("\nPassword Strength Analysis:\n");
    printf("Length: %d characters\n", strength->length);
    printf("Contains uppercase letters: %s\n", strength->hasUpper ? "Yes" : "No");
    printf("Contains lowercase letters: %s\n", strength->hasLower ? "Yes" : "No");
    printf("Contains digits: %s\n", strength->hasDigit ? "Yes" : "No");
    printf("Contains special characters: %s\n", strength->hasSpecial ? "Yes" : "No");
}

int isValidPassword(const PasswordStrength *strength) {
    return (strength->length >= MIN_PASSWORD_LENGTH) &&
           (strength->hasUpper || strength->hasLower) &&
           strength->hasDigit &&
           strength->hasSpecial;
}