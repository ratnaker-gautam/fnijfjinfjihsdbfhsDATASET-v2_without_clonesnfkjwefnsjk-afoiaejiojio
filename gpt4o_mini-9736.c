//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 30

int hasUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasLowercase(const char *password) {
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

int hasSpecialChar(const char *password) {
    const char specialChars[] = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int isValidLength(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

void checkPasswordStrength(const char *password) {
    if (!isValidLength(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    int strengthCriteria = hasUppercase(password) + hasLowercase(password) + hasDigit(password) + hasSpecialChar(password);

    switch (strengthCriteria) {
        case 4:
            printf("Password Strength: Very Strong\n");
            break;
        case 3:
            printf("Password Strength: Strong\n");
            break;
        case 2:
            printf("Password Strength: Fair\n");
            break;
        case 1:
            printf("Password Strength: Weak\n");
            break;
        default:
            printf("Password Strength: Very Weak. Add more variety to your password.\n");
            break;
    }
}

int main() {
    char password[100];
    
    printf("Enter your password (8-30 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character added by fgets
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    checkPasswordStrength(password);
    
    return 0;
}