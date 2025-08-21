//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: protected
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define MIN_UPPER 1
#define MIN_LOWER 1
#define MIN_DIGIT 1
#define MIN_SPECIAL 1

int checkLength(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

int checkUpperCase(const char *password) {
    int count = 0;
    while (*password) {
        if (isupper(*password)) {
            count++;
        }
        password++;
    }
    return count >= MIN_UPPER;
}

int checkLowerCase(const char *password) {
    int count = 0;
    while (*password) {
        if (islower(*password)) {
            count++;
        }
        password++;
    }
    return count >= MIN_LOWER;
}

int checkDigit(const char *password) {
    int count = 0;
    while (*password) {
        if (isdigit(*password)) {
            count++;
        }
        password++;
    }
    return count >= MIN_DIGIT;
}

int checkSpecialCharacters(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\",.<>?/\\|";
    int count = 0;
    while (*password) {
        if (strchr(specialChars, *password)) {
            count++;
        }
        password++;
    }
    return count >= MIN_SPECIAL;
}

void evaluatePasswordStrength(const char *password) {
    int lengthCheck = checkLength(password);
    int upperCheck = checkUpperCase(password);
    int lowerCheck = checkLowerCase(password);
    int digitCheck = checkDigit(password);
    int specialCheck = checkSpecialCharacters(password);

    int score = lengthCheck + upperCheck + lowerCheck + digitCheck + specialCheck;

    printf("Password Evaluation Results:\n");
    printf("Length Check >= %d: %s\n", MIN_LENGTH, lengthCheck ? "Pass" : "Fail");
    printf("Uppercase Check >= %d: %s\n", MIN_UPPER, upperCheck ? "Pass" : "Fail");
    printf("Lowercase Check >= %d: %s\n", MIN_LOWER, lowerCheck ? "Pass" : "Fail");
    printf("Digit Check >= %d: %s\n", MIN_DIGIT, digitCheck ? "Pass" : "Fail");
    printf("Special Character Check >= %d: %s\n", MIN_SPECIAL, specialCheck ? "Pass" : "Fail");

    if (score == 5) {
        printf("Password Strength: Strong\n");
    } else if (score >= 3) {
        printf("Password Strength: Moderate\n");
    } else {
        printf("Password Strength: Weak\n");
    }
}

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter your password (max length %d characters): ", MAX_LENGTH);
    fgets(password, sizeof(password), stdin);

    // Remove newline character from fgets
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    evaluatePasswordStrength(password);
    
    return 0;
}