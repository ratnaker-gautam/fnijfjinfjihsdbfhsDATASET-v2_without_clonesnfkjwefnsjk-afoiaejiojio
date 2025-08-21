//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int check_length(const char *password) {
    return strlen(password) >= 8; // Minimum length of 8
}

int check_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // Found an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase found
}

int check_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // Found a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase found
}

int check_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // Found a digit
        }
        password++;
    }
    return 0; // No digits found
}

int check_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1; // Found a special character
        }
        password++;
    }
    return 0; // No special characters found
}

void password_strength(const char *password) {
    int length_ok = check_length(password);
    int upper_ok = check_uppercase(password);
    int lower_ok = check_lowercase(password);
    int digit_ok = check_digit(password);
    int special_ok = check_special_char(password);

    int score = length_ok + upper_ok + lower_ok + digit_ok + special_ok;

    printf("Password: %s\n", password);
    printf("Strength Score: %d/5\n", score);

    if (score == 5) {
        printf("Strength: Very Strong\n");
    } else if (score == 4) {
        printf("Strength: Strong\n");
    } else if (score == 3) {
        printf("Strength: Moderate\n");
    } else if (score == 2) {
        printf("Strength: Weak\n");
    } else {
        printf("Strength: Very Weak\n");
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    if (fgets(password, sizeof(password), stdin) != NULL) {
        password[strcspn(password, "\n")] = 0; // Remove trailing newline
        password_strength(password);
    } else {
        printf("Error reading password.\n");
    }

    return 0;
}