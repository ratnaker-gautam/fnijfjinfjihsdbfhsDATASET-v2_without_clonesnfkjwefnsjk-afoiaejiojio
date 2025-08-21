//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int hasUpperCase(const char *password);
int hasLowerCase(const char *password);
int hasDigit(const char *password);
int hasSpecialCharacter(const char *password);
int isLengthValid(const char *password);

void evaluatePassword(const char *password) {
    int strengthScore = 0;

    if (isLengthValid(password)) {
        strengthScore++;
    }
    if (hasUpperCase(password)) {
        strengthScore++;
    }
    if (hasLowerCase(password)) {
        strengthScore++;
    }
    if (hasDigit(password)) {
        strengthScore++;
    }
    if (hasSpecialCharacter(password)) {
        strengthScore++;
    }

    switch (strengthScore) {
        case 0:
        case 1:
            printf("Password is weak. Please use a better password.\n");
            break;
        case 2:
            printf("Password is moderate. Consider enhancing its strength.\n");
            break;
        case 3:
            printf("Password is strong. Good job!\n");
            break;
        case 4:
        case 5:
            printf("Password is very strong! Excellent choice!\n");
            break;
        default:
            printf("Invalid password input.\n");
            break;
    }
}

int isLengthValid(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasSpecialCharacter(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[{]}|;:'\",<.>/?`~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int main() {
    char password[256];

    printf("Enter password to evaluate its strength: ");
    if (fgets(password, sizeof(password), stdin)) {
        size_t len = strlen(password);
        if (len > 0 && password[len - 1] == '\n') {
            password[len - 1] = '\0'; // Remove newline character
        }
        
        evaluatePassword(password);
    } else {
        printf("Error reading input.\n");
    }
    
    return 0;
}