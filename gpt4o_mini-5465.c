//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_UPPER 1
#define MIN_LOWER 1
#define MIN_DIGITS 1
#define MIN_SPECIAL 1

int check_length(const char *password) {
    return strlen(password) >= MIN_LENGTH;
}

int check_uppercase(const char *password) {
    int upper_count = 0;
    for (const char *p = password; *p; p++) {
        if (isupper(*p)) {
            upper_count++;
        }
    }
    return upper_count >= MIN_UPPER;
}

int check_lowercase(const char *password) {
    int lower_count = 0;
    for (const char *p = password; *p; p++) {
        if (islower(*p)) {
            lower_count++;
        }
    }
    return lower_count >= MIN_LOWER;
}

int check_digits(const char *password) {
    int digit_count = 0;
    for (const char *p = password; *p; p++) {
        if (isdigit(*p)) {
            digit_count++;
        }
    }
    return digit_count >= MIN_DIGITS;
}

int check_special(const char *password) {
    int special_count = 0;
    const char *special_chars = "!@#$%^&*()-_=+[]{};:,.<>?/";
    for (const char *p = password; *p; p++) {
        if (strchr(special_chars, *p)) {
            special_count++;
        }
    }
    return special_count >= MIN_SPECIAL;
}

void evaluate_password(const char *password) {
    printf("Evaluating password strength...\n");
    
    int length_valid = check_length(password);
    int upper_valid = check_uppercase(password);
    int lower_valid = check_lowercase(password);
    int digit_valid = check_digits(password);
    int special_valid = check_special(password);

    if (length_valid && upper_valid && lower_valid && digit_valid && special_valid) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak. Please address the following issues:\n");
        if (!length_valid) {
            printf(" - Minimum length of %d characters required.\n", MIN_LENGTH);
        }
        if (!upper_valid) {
            printf(" - At least %d uppercase letter required.\n", MIN_UPPER);
        }
        if (!lower_valid) {
            printf(" - At least %d lowercase letter required.\n", MIN_LOWER);
        }
        if (!digit_valid) {
            printf(" - At least %d digit required.\n", MIN_DIGITS);
        }
        if (!special_valid) {
            printf(" - At least %d special character required.\n", MIN_SPECIAL);
        }
    }
}

int main() {
    char password[256];

    printf("Enter the password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    evaluate_password(password);
    return 0;
}