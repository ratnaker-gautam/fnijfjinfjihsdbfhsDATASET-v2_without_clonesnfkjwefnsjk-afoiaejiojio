//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int checkLength(const char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0; // Length is invalid
    }
    return 1; // Length is valid
}

int checkUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // At least one uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letters
}

int checkLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // At least one lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letters
}

int checkDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // At least one digit
        }
        password++;
    }
    return 0; // No digits
}

int checkSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>/?";
    while (*password) {
        if (strchr(specialChars, *password) != NULL) {
            return 1; // At least one special character
        }
        password++;
    }
    return 0; // No special characters
}

int assessStrength(const char *password) {
    int strength = 0;
    strength += checkLength(password);
    strength += checkUppercase(password);
    strength += checkLowercase(password);
    strength += checkDigit(password);
    strength += checkSpecialChar(password);
    return strength; // Returns the count of criteria met
}

void provideFeedback(int strength) {
    if (strength < 3) {
        printf("Your password is weak. Try adding more complexity.\n");
    } else if (strength == 3) {
        printf("Your password is average. Consider using a mix of characters.\n");
    } else {
        printf("Your password is strong! Good job!\n");
    }
}

int main() {
    char password[MAX_LENGTH + 1];
    
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (8-20 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character at the end of the password, if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }
    
    int strength = assessStrength(password);
    printf("Strength assessment: %d out of 5 criteria met.\n", strength);
    provideFeedback(strength);

    return 0;
}