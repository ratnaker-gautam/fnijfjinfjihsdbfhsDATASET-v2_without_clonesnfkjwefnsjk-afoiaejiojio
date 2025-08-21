//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int is_strong_password(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    int length = strlen(password);

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }

    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    if (!has_upper) {
        printf("Password must contain at least one uppercase letter.\n");
    }
    if (!has_lower) {
        printf("Password must contain at least one lowercase letter.\n");
    }
    if (!has_digit) {
        printf("Password must contain at least one digit.\n");
    }
    if (!has_special) {
        printf("Password must contain at least one special character.\n");
    }

    return has_upper && has_lower && has_digit && has_special;
}

void print_password_strength(const char *password) {
    if (is_strong_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
}

int main() {
    char password[256];

    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from the input
    password[strcspn(password, "\n")] = 0;

    print_password_strength(password);

    return 0;
}