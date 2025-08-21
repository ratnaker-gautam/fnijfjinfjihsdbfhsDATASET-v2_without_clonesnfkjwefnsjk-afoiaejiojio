//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigit(const char *password);
int checkSpecial(const char *password);
void printStrength(int score);

int main() {
    char password[512];
    int score = 0;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove trailing newline character if present
    password[strcspn(password, "\n")] = 0;

    // Evaluate password conditions
    if (checkLength(password)) score++;
    if (checkUppercase(password)) score++;
    if (checkLowercase(password)) score++;
    if (checkDigit(password)) score++;
    if (checkSpecial(password)) score++;
  
    printf("\nEvaluating strength of your password...\n");
    printStrength(score);

    return 0;
}

// Function to check length
int checkLength(const char *password) {
    int len = strlen(password);
    if (len >= MIN_LENGTH && len <= MAX_LENGTH) {
        printf("✅ Length is valid.\n");
        return 1;
    } else {
        printf("❌ Length must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }
}

// Function to check for uppercase characters
int checkUppercase(const char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            printf("✅ Contains at least one uppercase letter.\n");
            return 1;
        }
    }
    printf("❌ Must contain at least one uppercase letter.\n");
    return 0;
}

// Function to check for lowercase characters
int checkLowercase(const char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            printf("✅ Contains at least one lowercase letter.\n");
            return 1;
        }
    }
    printf("❌ Must contain at least one lowercase letter.\n");
    return 0;
}

// Function to check for digits
int checkDigit(const char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            printf("✅ Contains at least one digit.\n");
            return 1;
        }
    }
    printf("❌ Must contain at least one digit.\n");
    return 0;
}

// Function to check for special characters
int checkSpecial(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(specialChars, password[i])) {
            printf("✅ Contains at least one special character.\n");
            return 1;
        }
    }
    printf("❌ Must contain at least one special character.\n");
    return 0;
}

// Function to print strength assessment
void printStrength(int score) {
    switch(score) {
        case 0:
        case 1:
            printf("🔴 Weak Password\n");
            break;
        case 2:
            printf("🟠 Moderate Password\n");
            break;
        case 3:
            printf("🟡 Strong Password\n");
            break;
        case 4:
        case 5:
            printf("🟢 Very Strong Password\n");
            break;
        default:
            printf("Invalid score!\n");
            break;
    }
}