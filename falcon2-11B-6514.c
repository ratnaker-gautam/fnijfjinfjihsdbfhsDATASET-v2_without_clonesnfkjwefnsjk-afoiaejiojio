//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to check password strength
int isStrongPassword(char* password) {
    int length = strlen(password);
    int countUpper = 0;
    int countLower = 0;
    int countDigit = 0;
    int countSpecial = 0;

    // Count uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            countUpper++;
        }
    }

    // Count lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            countLower++;
        }
    }

    // Count digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            countDigit++;
        }
    }

    // Count special characters
    for (int i = 0; i < length; i++) {
        if (isalnum(password[i])) {
            countSpecial++;
        }
    }

    // Check password strength
    if (length >= 8 && countUpper >= 1 && countLower >= 1 && countDigit >= 1 && countSpecial >= 1) {
        return 1; // Strong password
    } else {
        return 0; // Weak password
    }
}

int main() {
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character

    if (isStrongPassword(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}