//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Functions to check password strength
int has_lowercase(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_uppercase(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_digit(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_special_char(char *password) {
    char special_chars[] = "!@#$%^&*()-_=+[]{}|;:'\",<.>/?";
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(special_chars, password[i])) {
            return 1;
        }
    }
    return 0;
}

int check_length(char *password) {
    return strlen(password) >= 8 ? 1 : 0;
}

void evaluate_password_strength(char *password) {
    int score = 0;

    // Add points for each criteria met
    if (has_lowercase(password)) score++;
    if (has_uppercase(password)) score++;
    if (has_digit(password)) score++;
    if (has_special_char(password)) score++;
    if (check_length(password)) score++;

    // Print strength based on score
    switch (score) {
        case 0:
        case 1:
            printf("Password Strength: Weak\n");
            break;
        case 2:
            printf("Password Strength: Moderate\n");
            break;
        case 3:
        case 4:
            printf("Password Strength: Strong\n");
            break;
        default:
            printf("Password Strength: Unknown\n");
            break;
    }
}

int main() {
    char password[MAX_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    printf("Your entered password: %s\n", password);
    evaluate_password_strength(password);

    return 0;
}