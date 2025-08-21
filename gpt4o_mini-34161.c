//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define NUMERIC 0x1
#define LOWERCASE 0x2
#define UPPERCASE 0x4
#define SPECIAL 0x8

// Function declarations
void checkPasswordStrength(const char *password);
int calculateStrengthFlags(const char *password);
void printStrengthMessage(int strengthFlags, int length);

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character if present
    password[strcspn(password, "\n")] = 0;

    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
    } else {
        checkPasswordStrength(password);
    }

    return 0;
}

// Function to check the strength of the password
void checkPasswordStrength(const char *password) {
    int strengthFlags = calculateStrengthFlags(password);
    int length = strlen(password);
    printStrengthMessage(strengthFlags, length);
}

// Function to calculate strength flags
int calculateStrengthFlags(const char *password) {
    int flags = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            flags |= NUMERIC;
        } else if (islower(password[i])) {
            flags |= LOWERCASE;
        } else if (isupper(password[i])) {
            flags |= UPPERCASE;
        } else if (ispunct(password[i])) {
            flags |= SPECIAL;
        }
    }

    return flags;
}

// Function to print the strength message
void printStrengthMessage(int strengthFlags, int length) {
    int strengthScore = 0;
    
    // Checking which character types are present
    if (strengthFlags & NUMERIC) strengthScore++;
    if (strengthFlags & LOWERCASE) strengthScore++;
    if (strengthFlags & UPPERCASE) strengthScore++;
    if (strengthFlags & SPECIAL) strengthScore++;

    printf("Password Strength Assessment:\n");
    printf("Length: %d characters\n", length);
  
    if (strengthScore == 4) {
        printf("Strength: STRONG\n");
        printf("Your password is very secure!\n");
    } else if (strengthScore == 3) {
        printf("Strength: MODERATE\n");
        printf("Consider adding more unique elements to your password.\n");
    } else if (strengthScore == 2) {
        printf("Strength: WEAK\n");
        printf("Your password needs improvement. Try using a mix of characters.\n");
    } else {
        printf("Strength: VERY WEAK\n");
        printf("Please create a password with different character types and longer length.\n");
    }

    // Suggest improvements
    if (length < MIN_LENGTH) {
        printf("Suggestion: Increase the length of your password.\n");
    }
    if (!(strengthFlags & NUMERIC)) {
        printf("Suggestion: Include at least one number.\n");
    }
    if (!(strengthFlags & LOWERCASE)) {
        printf("Suggestion: Include at least one lowercase letter.\n");
    }
    if (!(strengthFlags & UPPERCASE)) {
        printf("Suggestion: Include at least one uppercase letter.\n");
    }
    if (!(strengthFlags & SPECIAL)) {
        printf("Suggestion: Include at least one special character (e.g., !@#$%^&*).\n");
    }
}