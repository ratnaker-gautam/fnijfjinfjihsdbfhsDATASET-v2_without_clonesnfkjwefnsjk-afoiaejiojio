//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define SPECIAL_CHARS "!@#$%^&*()-_=+[]{}|;:'\",.<>?/~`"

int has_lowercase(char *password) {
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) return 1;
    }
    return 0;
}

int has_uppercase(char *password) {
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) return 1;
    }
    return 0;
}

int has_digit(char *password) {
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) return 1;
    }
    return 0;
}

int has_special_char(char *password) {
    for (int i = 0; password[i]; i++) {
        if (strchr(SPECIAL_CHARS, password[i])) return 1;
    }
    return 0;
}

int is_valid_length(char *password) {
    int len = strlen(password);
    return len >= MIN_LENGTH && len <= MAX_LENGTH;
}

void check_password_strength(char *password) {
    if (!is_valid_length(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    int lower = has_lowercase(password);
    int upper = has_uppercase(password);
    int digit = has_digit(password);
    int special = has_special_char(password);

    if (lower + upper + digit + special < 3) {
        printf("Password is too weak. Increase complexity.\n");
    } else if (lower && upper && digit && special) {
        printf("Password is strong! Well done!\n");
    } else {
        printf("Password is medium. Consider adding more variety.\n");
    }
}

void paranoid_guard() {
    printf("WARNING: Entering password evaluation mode. Maintain vigilance!\n");
}

int main() {
    char password[MAX_LENGTH + 1];

    paranoid_guard(); // Prepare user for a strong evaluation

    printf("Enter your password for a strength assessment (maximum %d characters): ", MAX_LENGTH);
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character, if present
    password[strcspn(password, "\n")] = 0;

    check_password_strength(password);

    // Final message by the guardian
    printf("Remember: A strong password is your first line of defense!\n");
    printf("Keep your passwords safe and never share them with anyone!\n");

    return 0;
}