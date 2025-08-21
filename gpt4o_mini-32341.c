//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 20

// Function prototypes
int isStrongPassword(const char *password);
void getPassword(char *password, size_t size);
void displayPasswordStrength(int strength);

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];
    
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password (8 to 20 characters): ");
    
    getPassword(password, sizeof(password));
    
    int strength = isStrongPassword(password);
    displayPasswordStrength(strength);
    
    return 0;
}

void getPassword(char *password, size_t size) {
    // Limit how many characters user can input
    fgets(password, size, stdin);
    
    // Remove the newline character from input
    size_t len = strlen(password);
    if (len > 0 && password[len-1] == '\n') {
        password[len-1] = '\0';
    }
}

int isStrongPassword(const char *password) {
    int length = strlen(password);
    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        return 0; // Invalid length
    }

    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (ispunct(password[i])) {
            hasSpecial = 1;
        }
    }
    
    return hasUpper + hasLower + hasDigit + hasSpecial; // returns the strength score
}

void displayPasswordStrength(int strength) {
    switch (strength) {
        case 0:
            printf("Your password is too weak. Please try again.\n");
            break;
        case 1:
            printf("Your password is weak. Consider adding more complexity.\n");
            break;
        case 2:
            printf("Your password is moderate. A combination of different characters will enhance it.\n");
            break;
        case 3:
            printf("Your password is strong! Good job!\n");
            break;
        case 4:
            printf("Your password is very strong! Excellent choice!\n");
            break;
        default:
            printf("An unexpected error occurred while checking password strength.\n");
            break;
    }
}