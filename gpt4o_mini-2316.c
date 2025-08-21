//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int has_upper(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_lower(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_digit(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_special(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:,.<>?";
    for (int i = 0; password[i]; i++) {
        if (strchr(special_chars, password[i])) {
            return 1;
        }
    }
    return 0;
}

int is_strong_password(const char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0; // Invalid length
    }
    if (!has_upper(password) || !has_lower(password) || !has_digit(password) || !has_special(password)) {
        return 0; // Doesn't meet criteria
    }
    return 1; // Strong password
}

void display_strength(int strength) {
    if (strength) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak. Please ensure it contains:\n");
        printf("- At least one uppercase letter\n");
        printf("- At least one lowercase letter\n");
        printf("- At least one digit\n");
        printf("- At least one special character\n");
        printf("- Length between %d and %d characters\n", MIN_LENGTH, MAX_LENGTH);
    }
}

int main() {
    char password[100];
    
    printf("Enter your password: ");
    if (fgets(password, sizeof(password), stdin) != NULL) {
        // Remove newline character if present
        password[strcspn(password, "\n")] = 0;

        int strength = is_strong_password(password);
        display_strength(strength);
    } else {
        printf("Error reading password.\n");
    }

    return 0;
}