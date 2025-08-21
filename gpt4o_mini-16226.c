//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int isLengthValid(const char *password);
int hasUpperCase(const char *password);
int hasLowerCase(const char *password);
int hasDigit(const char *password);
int hasSpecialChar(const char *password);
int checkPasswordStrength(const char *password);
void displayStrength(int strength);

int main() {
    char password[256];
    
    printf("Welcome to the Password Strength Checker!\n");
    printf("Enter a password (between %d and %d characters): ", MIN_LENGTH, MAX_LENGTH);
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from the input
    password[strcspn(password, "\n")] = 0;

    int strength = checkPasswordStrength(password);
    displayStrength(strength);

    return 0;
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

int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-+<>?";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int checkPasswordStrength(const char *password) {
    int score = 0;

    if (isLengthValid(password)) {
        score++;
    }
    if (hasUpperCase(password)) {
        score++;
    }
    if (hasLowerCase(password)) {
        score++;
    }
    if (hasDigit(password)) {
        score++;
    }
    if (hasSpecialChar(password)) {
        score++;
    }

    return score;
}

void displayStrength(int strength) {
    switch (strength) {
        case 0:
        case 1: 
            printf("Password Strength: Very Weak\n");
            break;
        case 2: 
            printf("Password Strength: Weak\n");
            break;
        case 3: 
            printf("Password Strength: Moderate\n");
            break;
        case 4: 
            printf("Password Strength: Strong\n");
            break;
        case 5: 
            printf("Password Strength: Very Strong\n");
            break;
        default:
            printf("Password Strength: Unknown\n");
            break;
    }
}