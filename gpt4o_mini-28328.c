//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
void assessPasswordStrength(const char *password);
int hasUpperCase(const char *password);
int hasLowerCase(const char *password);
int hasDigit(const char *password);
int hasSpecialChar(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("🎉 Welcome to the Password Strength Checker! 🎉\n");
    printf("Please enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    // Read password and trim newline character
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;  // Removing the trailing newline

    // Check if the password is empty
    if (strlen(password) == 0) {
        printf("😱 Oops! You need to enter a password!\n");
        return 1;
    }

    // Assess the strength of the password
    assessPasswordStrength(password);
    
    return 0;
}

void assessPasswordStrength(const char *password) {
    int length = strlen(password);
    int upper = hasUpperCase(password);
    int lower = hasLowerCase(password);
    int digit = hasDigit(password);
    int special = hasSpecialChar(password);

    printf("🧐 Analyzing your password...\n");
    printf("Length: %d\n", length);
    
    // Strength criteria
    if (length < 6) {
        printf("🔴 Very Weak: Your password should be at least 6 characters long!\n");
    } else if (length < 8 || (upper + lower + digit + special < 2)) {
        printf("🟠 Weak: Consider adding more variety!\n");
    } else if (length < 12 || (upper + lower + digit + special < 3)) {
        printf("🟡 Moderate: Not bad, but can be stronger!\n");
    } else {
        printf("🟢 Strong: Wow! Your password is very strong!\n");
    }

    // Additional reminders
    if (!upper) {
        printf("🔴 Hint: Add at least one uppercase letter!\n");
    }
    if (!lower) {
        printf("🔴 Hint: Add at least one lowercase letter!\n");
    }
    if (!digit) {
        printf("🔴 Hint: Add at least one digit!\n");
    }
    if (!special) {
        printf("🔴 Hint: Add at least one special character (like @, #, $, etc.)!\n");
    }
}

int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasLowerCase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasDigit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int hasSpecialChar(const char *password) {
    while (*password) {
        if (ispunct((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}