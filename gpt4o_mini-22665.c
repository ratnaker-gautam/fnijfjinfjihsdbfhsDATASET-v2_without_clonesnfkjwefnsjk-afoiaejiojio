//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int has_lowercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_uppercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_digit(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_+=<>?";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i])) {
            return 1;
        }
    }
    return 0;
}

int is_valid_length(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

void assess_password_strength(const char *password) {
    if (!is_valid_length(password)) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }
    
    int strength_score = 0;

    if (has_lowercase(password)) strength_score++;
    if (has_uppercase(password)) strength_score++;
    if (has_digit(password)) strength_score++;
    if (has_special_char(password)) strength_score++;

    switch (strength_score) {
        case 0:
        case 1:
            printf("Password strength: Weak\n");
            break;
        case 2:
            printf("Password strength: Moderate\n");
            break;
        case 3:
        case 4:
            printf("Password strength: Strong\n");
            break;
        default:
            printf("Error in password strength assessment.\n");
    }
}

int main() {
    char password[256];

    printf("Enter your password for strength assessment: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove the newline character read by fgets
    password[strcspn(password, "\n")] = '\0';

    assess_password_strength(password);

    return 0;
}