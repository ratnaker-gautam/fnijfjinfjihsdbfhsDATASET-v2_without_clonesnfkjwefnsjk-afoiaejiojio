//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
void check_password_strength(const char *password);
int is_strong_password(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, sizeof(password), stdin);

    // Remove newline character if it is present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    check_password_strength(password);
    return 0;
}

void check_password_strength(const char *password) {
    if (is_strong_password(password)) {
        printf("Your password is Strong!\n");
    } else if (strlen(password) >= 8) {
        printf("Your password is Moderate.\n");
    } else {
        printf("Your password is Weak.\n");
    }
}

int is_strong_password(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char *special_characters = "!@#$%^&*()-_+=<>?/";

    // Check each character of the password
    for (size_t i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (strchr(special_characters, password[i])) {
            has_special = 1;
        }
    }

    // A strong password must have all four character types
    return has_upper && has_lower && has_digit && has_special;
}