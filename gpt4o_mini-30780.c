//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: visionary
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
void checkPasswordStrength(const char *password);

int main() {
    char password[256];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    
    // Get the password input from the user
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input
    password[strcspn(password, "\n")] = 0;

    // Evaluating the strength of the password
    checkPasswordStrength(password);

    return 0;
}

int isLengthValid(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

int hasUpperCase(const char *password) {
    for(int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

int hasLowerCase(const char *password) {
    for(int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

int hasDigit(const char *password) {
    for(int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\",.<>?/";
    for(int i = 0; password[i] != '\0'; i++) {
        if (strchr(specialChars, password[i])) {
            return 1;
        }
    }
    return 0;
}

void checkPasswordStrength(const char *password) {
    printf("Evaluating password strength...\n");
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

    switch (score) {
        case 1:
            printf("Your password is Weak.\n");
            break;
        case 2:
            printf("Your password is Moderate.\n");
            break;
        case 3:
            printf("Your password is Strong.\n");
            break;
        case 4:
        case 5:
            printf("Your password is Very Strong!\n");
            break;
        default:
            printf("Your password is Invalid!\n");
            break;
    }

    // Giving additional feedback based on the password contents
    if (score < 3) {
        printf("Consider adding more complexity to your password.\n");
        printf("Use a mix of uppercase, lowercase, digits, and special characters.\n");
    } else {
        printf("Great job! Your password meets the strength requirements.\n");
    }
}