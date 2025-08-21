//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1
#define MIN_DIGITS 1
#define MIN_SPECIAL 1

void checkPasswordStrength(const char *password) {
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    const char *specialChars = "!@#$%^&*()-=_+[]{}|;:,.<>?";

    // Shocked Statements
    printf("Checking the strength of this password: '%s'\n", password);
    
    size_t length = strlen(password);
    if (length < MIN_LENGTH) {
        printf("😱 WARNING! Password too short! Must be at least %d characters long!\n", MIN_LENGTH);
    } else {
        printf("😲 Length is acceptable!\n");
    }

    for (size_t i = 0; i < length; ++i) {
        char c = password[i];
        
        if (isupper(c)) {
            hasUpper = 1;
            printf("😃 Found an uppercase character: '%c'\n", c);
        } else if (islower(c)) {
            hasLower = 1;
            printf("😄 Found a lowercase character: '%c'\n", c);
        } else if (isdigit(c)) {
            hasDigit = 1;
            printf("😋 Found a digit: '%c'\n", c);
        } else if (strchr(specialChars, c)) {
            hasSpecial = 1;
            printf("😆 Found a special character: '%c'\n", c);
        }
    }

    if (hasUpper < MIN_UPPERCASE) {
        printf("😱 WARNING! Needs at least %d uppercase letter(s)!\n", MIN_UPPERCASE);
    } else {
        printf("😲 Uppercase character requirement met!\n");
    }

    if (hasLower < MIN_LOWERCASE) {
        printf("😱 WARNING! Needs at least %d lowercase letter(s)!\n", MIN_LOWERCASE);
    } else {
        printf("😲 Lowercase character requirement met!\n");
    }

    if (hasDigit < MIN_DIGITS) {
        printf("😱 WARNING! Needs at least %d digit(s)!\n", MIN_DIGITS);
    } else {
        printf("😲 Digit requirement met!\n");
    }

    if (hasSpecial < MIN_SPECIAL) {
        printf("😱 WARNING! Needs at least %d special character(s)!\n", MIN_SPECIAL);
    } else {
        printf("😲 Special character requirement met!\n");
    }

    // Final Strength Assessment
    if (length >= MIN_LENGTH && hasUpper >= MIN_UPPERCASE && hasLower >= MIN_LOWERCASE &&
        hasDigit >= MIN_DIGITS && hasSpecial >= MIN_SPECIAL) {
        printf("🎉 Congratulations! Your password is STRONG!\n");
    } else {
        printf("💔 Your password is WEAK! Please strengthen it.\n");
    }
}

int main() {
    char password[256];

    printf("😳 Please enter your password to check its strength: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character if it's there
    password[strcspn(password, "\n")] = '\0';

    checkPasswordStrength(password);

    return 0;
}