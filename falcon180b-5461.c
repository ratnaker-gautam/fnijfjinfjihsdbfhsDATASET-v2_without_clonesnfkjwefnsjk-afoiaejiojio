//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 1024 // Maximum length of password

// Function to check if password contains at least one uppercase letter
int contains_uppercase(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if password contains at least one lowercase letter
int contains_lowercase(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if password contains at least one digit
int contains_digit(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if password contains at least one special character
int contains_special_char(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check password strength
int check_password_strength(char *password) {
    int strength = 0;
    if (contains_uppercase(password)) {
        strength++;
    }
    if (contains_lowercase(password)) {
        strength++;
    }
    if (contains_digit(password)) {
        strength++;
    }
    if (contains_special_char(password)) {
        strength++;
    }
    if (strlen(password) >= 8) {
        strength++;
    }
    return strength;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password:\n");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    int strength = check_password_strength(password);
    printf("Password strength: %d\n", strength);
    return 0;
}