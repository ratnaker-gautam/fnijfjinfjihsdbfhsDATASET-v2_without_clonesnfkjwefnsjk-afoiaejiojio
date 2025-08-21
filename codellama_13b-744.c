//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>

// Function to check if a password is strong
int check_password(char *password) {
    // Check if password is not empty
    if (strlen(password) == 0) {
        return 0;
    }

    // Check if password contains at least 8 characters
    if (strlen(password) < 8) {
        return 0;
    }

    // Check if password contains at least one uppercase letter, one lowercase letter, and one number
    if (!strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") || !strpbrk(password, "abcdefghijklmnopqrstuvwxyz") || !strpbrk(password, "0123456789")) {
        return 0;
    }

    // Check if password contains at least one special character
    if (!strpbrk(password, "!@#$%^&*()_+-=[]{}|;:',./<>?")) {
        return 0;
    }

    return 1;
}

// Function to check if a password is weak
int check_weak_password(char *password) {
    // Check if password is not empty
    if (strlen(password) == 0) {
        return 1;
    }

    // Check if password contains at least 8 characters
    if (strlen(password) < 8) {
        return 1;
    }

    // Check if password contains at least one uppercase letter, one lowercase letter, and one number
    if (!strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") || !strpbrk(password, "abcdefghijklmnopqrstuvwxyz") || !strpbrk(password, "0123456789")) {
        return 1;
    }

    // Check if password contains at least one special character
    if (!strpbrk(password, "!@#$%^&*()_+-=[]{}|;:',./<>?")) {
        return 1;
    }

    return 0;
}

int main() {
    char password[100];

    printf("Enter a password: ");
    scanf("%99s", password);

    // Check if password is strong
    if (check_password(password)) {
        printf("Strong password!\n");
    } else {
        printf("Weak password!\n");
    }

    // Check if password is weak
    if (check_weak_password(password)) {
        printf("Weak password!\n");
    } else {
        printf("Strong password!\n");
    }

    return 0;
}