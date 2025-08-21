//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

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
    const char *special_chars = "!@#$%^&*()-_+=<>?{}[]|:;";
    for (int i = 0; password[i]; i++) {
        if (strchr(special_chars, password[i])) {
            return 1;
        }
    }
    return 0;
}

int is_strong_password(const char *password) {
    if (strlen(password) < MIN_LENGTH) {
        return 0; // Not strong if too short
    }
    if (!has_upper(password)) {
        return 0; // Needs at least one uppercase letter
    }
    if (!has_lower(password)) {
        return 0; // Needs at least one lowercase letter
    }
    if (!has_digit(password)) {
        return 0; // Needs at least one digit
    }
    if (!has_special(password)) {
        return 0; // Needs at least one special character
    }
    return 1; // All conditions met
}

void password_strength_info(int strength) {
    if (strength) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak! Consider improving it by:\n");
        printf("- Using at least %d characters.\n", MIN_LENGTH);
        printf("- Including uppercase letters.\n");
        printf("- Including lowercase letters.\n");
        printf("- Including digits.\n");
        printf("- Including special characters.\n");
    }
}

void get_password(char *password, size_t size) {
    printf("Enter your password: ");
    fgets(password, size, stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character
}

int main() {
    char password[256];

    get_password(password, sizeof(password));
    
    int strength = is_strong_password(password);
    password_strength_info(strength);
    
    return 0;
}