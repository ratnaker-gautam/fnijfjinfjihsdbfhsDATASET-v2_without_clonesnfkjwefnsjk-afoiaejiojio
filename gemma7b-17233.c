//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PASSWORD_LENGTH 16

typedef struct _PasswordStrength {
    int strength;
    char message[256];
} PasswordStrength;

PasswordStrength checkPasswordStrength(char* password) {
    PasswordStrength strength = {0, ""};

    // Check for minimum length
    if (strlen(password) < PASSWORD_LENGTH) {
        strength.strength = 1;
        strcpy(strength.message, "Password too short!");
    }

    // Check for uppercase letter
    if (!strchr(password, 'A')) {
        strength.strength = 2;
        strcpy(strength.message, "Missing uppercase letter!");
    }

    // Check for lowercase letter
    if (!strchr(password, 'a')) {
        strength.strength = 3;
        strcpy(strength.message, "Missing lowercase letter!");
    }

    // Check for number
    if (!strchr(password, '0') || !strchr(password, '9')) {
        strength.strength = 4;
        strcpy(strength.message, "Missing number!");
    }

    // Check for symbol
    if (!strchr(password, '$') && !strchr(password, '%') &&
        !strchr(password, '&') && !strchr(password, '*')) {
        strength.strength = 5;
        strcpy(strength.message, "Missing symbol!");
    }

    return strength;
}

int main() {
    char password[PASSWORD_LENGTH] = "";

    printf("Enter your password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    PasswordStrength strength = checkPasswordStrength(password);

    switch (strength.strength) {
        case 0:
            printf("Password strength: Weak\n");
            printf("Message: %s\n", strength.message);
            break;
        case 1:
            printf("Password strength: Moderate\n");
            printf("Message: %s\n", strength.message);
            break;
        case 2:
            printf("Password strength: Good\n");
            printf("Message: %s\n", strength.message);
            break;
        case 3:
            printf("Password strength: Strong\n");
            printf("Message: %s\n", strength.message);
            break;
        case 4:
            printf("Password strength: Very Strong\n");
            printf("Message: %s\n", strength.message);
            break;
        case 5:
            printf("Password strength: Excellent\n");
            printf("Message: %s\n", strength.message);
            break;
    }

    return 0;
}