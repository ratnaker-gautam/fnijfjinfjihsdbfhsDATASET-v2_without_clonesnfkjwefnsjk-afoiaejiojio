//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char* password) {
    // Length should be at least 8 characters
    if (strlen(password) < 8) {
        printf("Password length is too short.\n");
        return 0;
    }

    // Check for lowercase, uppercase, and digit
    int lowercase = 0, uppercase = 0, digit = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isalpha(password[i])) {
            if (islower(password[i])) {
                lowercase++;
            } else {
                uppercase++;
            }
        } else if (isdigit(password[i])) {
            digit++;
        }
    }

    // Check for special characters
    if (strchr("!@#$%^&*()-_=+[{]}\|;:'\",<.>/?", password)!= NULL) {
        printf("Password contains special characters.\n");
        return 0;
    }

    // Check for repeated characters
    int repeatCount = 0;
    for (int i = 0; i < strlen(password); i++) {
        for (int j = i + 1; j < strlen(password); j++) {
            if (password[i] == password[j]) {
                repeatCount++;
            }
        }
    }
    if (repeatCount > 1) {
        printf("Password has repeated characters.\n");
        return 0;
    }

    // If all conditions pass, return 1
    return 1;
}

int main() {
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character from input

    int passwordStrength = checkPasswordStrength(password);

    if (passwordStrength == 1) {
        printf("Password strength is strong.\n");
    } else {
        printf("Password strength is weak.\n");
    }

    return 0;
}