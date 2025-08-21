//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int isValidLength(const char* password);
int hasUpperCase(const char* password);
int hasLowerCase(const char* password);
int hasDigit(const char* password);
int hasSpecialChar(const char* password);
void checkPasswordStrength(const char* password);

int main() {
    char password[256];

    printf("Enter a password to check its strength: ");
    scanf("%255s", password);

    checkPasswordStrength(password);
    return 0;
}

int isValidLength(const char* password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

int hasUpperCase(const char* password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasLowerCase(const char* password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasDigit(const char* password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasSpecialChar(const char* password) {
    const char* specialChars = "!@#$%^&*()-_=+[]{};:'\",.<>?/\\|`~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

void checkPasswordStrength(const char* password) {
    if (!isValidLength(password)) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    int strengthPoints = 0;
    
    if (hasUpperCase(password)) strengthPoints++;
    if (hasLowerCase(password)) strengthPoints++;
    if (hasDigit(password)) strengthPoints++;
    if (hasSpecialChar(password)) strengthPoints++;

    switch (strengthPoints) {
        case 4:
            printf("Password strength: Very Strong\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        case 2:
            printf("Password strength: Moderate\n");
            break;
        case 1:
            printf("Password strength: Weak\n");
            break;
        default:
            printf("Password strength: Very Weak\n");
            break;
    }
}