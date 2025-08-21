//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char* password) {
    // Length check
    if (strlen(password) < 8) {
        printf("Password is too short!\n");
        return 0;
    }
    
    // Presence of uppercase, lowercase, digit, and special character checks
    int uppercase = 0, lowercase = 0, digit = 0, special = 0;
    
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            uppercase++;
        }
        if (islower(password[i])) {
            lowercase++;
        }
        if (isdigit(password[i])) {
            digit++;
        }
        if (isalnum(password[i])) {
            special++;
        }
    }
    
    if (uppercase == 0 || lowercase == 0 || digit == 0 || special == 0) {
        printf("Password is missing at least one character type!\n");
        return 0;
    }
    
    // Password complexity check
    int complexity = uppercase + lowercase + digit + special;
    if (complexity < 3) {
        printf("Password complexity is low!\n");
        return 0;
    }
    
    printf("Password is strong!\n");
    return 1;
}

int main() {
    char password[] = "MyPassword123!";
    if (checkPasswordStrength(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is not strong!\n");
    }
    
    return 0;
}