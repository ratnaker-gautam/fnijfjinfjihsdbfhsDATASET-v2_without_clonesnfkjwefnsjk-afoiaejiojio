//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int isLengthValid(const char *password);
int hasUppercase(const char *password);
int hasLowercase(const char *password);
int hasDigit(const char *password);
int hasSpecialCharacter(const char *password);
int calculateStrengthScore(const char *password);
void evaluateStrength(int score);

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if it exists
    password[strcspn(password, "\n")] = 0; 

    int strengthScore = calculateStrengthScore(password);
    evaluateStrength(strengthScore);

    return 0;
}

int isLengthValid(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

int hasUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) return 1;
        password++;
    }
    return 0;
}

int hasLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) return 1;
        password++;
    }
    return 0;
}

int hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) return 1;
        password++;
    }
    return 0;
}

int hasSpecialCharacter(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\",.<>?/";
    while (*password) {
        if (strchr(specialChars, *password)) return 1;
        password++;
    }
    return 0;
}

int calculateStrengthScore(const char *password) {
    int score = 0;

    if (isLengthValid(password)) score++;
    if (hasUppercase(password)) score++;
    if (hasLowercase(password)) score++;
    if (hasDigit(password)) score++;
    if (hasSpecialCharacter(password)) score++;

    return score;
}

void evaluateStrength(int score) {
    switch (score) {
        case 0:
        case 1:
            printf("Password strength: Very Weak\n");
            break;
        case 2:
            printf("Password strength: Weak\n");
            break;
        case 3:
            printf("Password strength: Moderate\n");
            break;
        case 4:
            printf("Password strength: Strong\n");
            break;
        case 5:
            printf("Password strength: Very Strong\n");
            break;
        default:
            printf("Password strength: Invalid\n");
            break;
    }
}