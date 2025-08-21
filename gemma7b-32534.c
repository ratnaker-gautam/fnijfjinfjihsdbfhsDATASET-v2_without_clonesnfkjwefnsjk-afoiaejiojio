//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

#define MAX_PASSWORD_LENGTH 255

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int strength;
} password_t;

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Calculate password strength
    strength = calculate_password_strength(password);

    // Display password strength
    switch (strength) {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Strong\n");
            break;
        case 3:
            printf("Password strength: Very Strong\n");
            break;
        default:
            printf("Error: Invalid password strength\n");
            break;
    }

    return 0;
}

int calculate_password_strength(char *password) {
    int strength = 0;
    int i = 0;

    // Check for minimum length
    if (strlen(password) < 8) {
        strength--;
    }

    // Check for uppercase letter
    for (i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            strength++;
        }
    }

    // Check for lowercase letter
    for (i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            strength++;
        }
    }

    // Check for number
    for (i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            strength++;
        }
    }

    // Check for symbol
    for (i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            strength++;
        }
    }

    return strength;
}