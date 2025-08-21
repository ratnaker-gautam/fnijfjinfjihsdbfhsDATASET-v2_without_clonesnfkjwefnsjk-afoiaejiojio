//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8

typedef enum {
    WEAK,
    MEDIUM,
    STRONG
} PasswordStrength;

int has_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-+=<>?{}[]|";
    while (*password) {
        if (strchr(special_chars, (unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

PasswordStrength assess_password_strength(const char *password) {
    if (strlen(password) < MIN_PASSWORD_LENGTH) {
        return WEAK;
    }

    int conditions_met = 0;

    if (has_uppercase(password)) {
        conditions_met++;
    }
    if (has_lowercase(password)) {
        conditions_met++;
    }
    if (has_digit(password)) {
        conditions_met++;
    }
    if (has_special_char(password)) {
        conditions_met++;
    }

    if (conditions_met >= 3) {
        return STRONG;
    } else if (conditions_met == 2) {
        return MEDIUM;
    } else {
        return WEAK;
    }
}

void print_strength(PasswordStrength strength) {
    switch (strength) {
        case WEAK:
            printf("The password is WEAK.\n");
            break;
        case MEDIUM:
            printf("The password is MEDIUM.\n");
            break;
        case STRONG:
            printf("The password is STRONG.\n");
            break;
        default:
            printf("Unknown strength.\n");
    }
}

int main() {
    char password[100];
    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input
    password[strcspn(password, "\n")] = 0;

    PasswordStrength strength = assess_password_strength(password);
    print_strength(strength);

    return 0;
}