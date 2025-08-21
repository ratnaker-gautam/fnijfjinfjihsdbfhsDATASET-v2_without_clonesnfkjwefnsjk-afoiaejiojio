//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int has_upper(const char *password) {
    int upper = 0;
    while (*password) {
        if (isupper((unsigned char)*password)) {
            upper = 1;
            break;
        }
        password++;
    }
    return upper;
}

int has_lower(const char *password) {
    int lower = 0;
    while (*password) {
        if (islower((unsigned char)*password)) {
            lower = 1;
            break;
        }
        password++;
    }
    return lower;
}

int has_digit(const char *password) {
    int digit = 0;
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            digit = 1;
            break;
        }
        password++;
    }
    return digit;
}

int has_special(const char *password) {
    int special = 0;
    while (*password) {
        if (ispunct((unsigned char)*password)) {
            special = 1;
            break;
        }
        password++;
    }
    return special;
}

int is_length_valid(const char *password) {
    size_t len = strlen(password);
    return (len >= MIN_LENGTH && len <= MAX_LENGTH);
}

void check_password_strength(const char *password) {
    if (!is_length_valid(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    int upper = has_upper(password);
    int lower = has_lower(password);
    int digit = has_digit(password);
    int special = has_special(password);

    printf("Password strength assessment:\n");
    if (upper) {
        printf(" - Contains uppercase letters.\n");
    } else {
        printf(" - Does NOT contain uppercase letters.\n");
    }

    if (lower) {
        printf(" - Contains lowercase letters.\n");
    } else {
        printf(" - Does NOT contain lowercase letters.\n");
    }

    if (digit) {
        printf(" - Contains numbers.\n");
    } else {
        printf(" - Does NOT contain numbers.\n");
    }

    if (special) {
        printf(" - Contains special characters.\n");
    } else {
        printf(" - Does NOT contain special characters.\n");
    }

    if (upper && lower && digit && special) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak, consider making it stronger.\n");
    }
}

int main() {
    char password[100];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove trailing newline character

    check_password_strength(password);
    
    return 0;
}