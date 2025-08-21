//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: creative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32

int check_length(const char *password) {
    int len = strlen(password);
    return len >= MIN_LENGTH && len <= MAX_LENGTH;
}

int check_upper(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int check_lower(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int check_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int check_special(const char *password) {
    const char *special_chars = "!@#$%^&*()_+-=[]{}|;:',.<>?/";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int check_repeated_characters(const char *password) {
    int count = 1;
    for (int i = 1; i < strlen(password); i++) {
        if (password[i] == password[i - 1]) {
            count++;
            if (count >= 3) {
                return 1; // 3 or more repeated characters
            }
        } else {
            count = 1;
        }
    }
    return 0;
}

void assess_password_strength(const char *password) {
    if (!check_length(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
    } else if (!check_upper(password)) {
        printf("Password must contain at least one uppercase letter.\n");
    } else if (!check_lower(password)) {
        printf("Password must contain at least one lowercase letter.\n");
    } else if (!check_digit(password)) {
        printf("Password must contain at least one digit.\n");
    } else if (!check_special(password)) {
        printf("Password must contain at least one special character.\n");
    } else if (check_repeated_characters(password)) {
        printf("Password must not contain three or more identical characters in a row.\n");
    } else {
        printf("Congratulations! Your password is strong.\n");
        return;
    }
    printf("Your password is weak. Please try again!\n");
}

int main() {
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    assess_password_strength(password);
    return 0;
}