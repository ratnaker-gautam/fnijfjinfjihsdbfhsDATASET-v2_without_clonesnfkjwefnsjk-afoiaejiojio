//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 128
#define CHAR_TYPES 4

void check_password_strength(const char *password);
int has_lowercase(const char *password);
int has_uppercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
void display_strength(int strength_score);

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];

    printf("====================================\n");
    printf("       Password Strength Checker     \n");
    printf("====================================\n");
    
    while (1) {
        printf("Enter your password: ");
        if (fgets(password, sizeof(password), stdin) != NULL) {
            // Remove newline character from string
            password[strcspn(password, "\n")] = 0;
            if (strlen(password) > 0) {
                check_password_strength(password);
            } else {
                printf("Empty password! Please enter a value.\n");
            }
        }
    }
    return 0;
}

void check_password_strength(const char *password) {
    int length_score = 0;
    int complexity_score = 0;

    int length = strlen(password);
    if (length >= PASSWORD_MIN_LENGTH) {
        length_score = 1;
    } 
    if (length >= PASSWORD_MIN_LENGTH + 4) {
        length_score = 2;
    } 
    if (length >= PASSWORD_MIN_LENGTH + 8) {
        length_score = 3;
    }

    complexity_score += has_lowercase(password);
    complexity_score += has_uppercase(password);
    complexity_score += has_digit(password);
    complexity_score += has_special_char(password);

    int strength_score = length_score + complexity_score;

    display_strength(strength_score);
}

int has_lowercase(const char *password) {
    for (const char *p = password; *p; p++) {
        if (islower(*p)) {
            return 1; // Found a lowercase character
        }
    }
    return 0; // No lowercase characters found
}

int has_uppercase(const char *password) {
    for (const char *p = password; *p; p++) {
        if (isupper(*p)) {
            return 1; // Found an uppercase character
        }
    }
    return 0; // No uppercase characters found
}

int has_digit(const char *password) {
    for (const char *p = password; *p; p++) {
        if (isdigit(*p)) {
            return 1; // Found a digit
        }
    }
    return 0; // No digits found
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    for (const char *p = password; *p; p++) {
        if (strchr(special_chars, *p)) {
            return 1; // Found a special character
        }
    }
    return 0; // No special characters found
}

void display_strength(int strength_score) {
    printf("\nPassword Strength: ");
    switch (strength_score) {
        case 0:
        case 1:
            printf("Very Weak\n");
            break;
        case 2:
            printf("Weak\n");
            break;
        case 3:
            printf("Moderate\n");
            break;
        case 4:
            printf("Strong\n");
            break;
        case 5:
        case 6:
            printf("Very Strong\n");
            break;
        default:
            printf("Error calculating strength!\n");
    }
    printf("====================================\n\n");
}