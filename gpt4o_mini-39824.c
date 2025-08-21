//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 128

// Function to check the strength of the password
int passwordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    if (length < 8) {
        return 0; // Too short
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (strchr("!@#$%^&*()", password[i])) {
            hasSpecial = 1;
        }
    }

    // Determining password strength
    if (hasUpper && hasLower && hasDigit && hasSpecial) {
        return 4; // Very strong
    } else if (hasUpper && hasLower && hasDigit) {
        return 3; // Strong
    } else if ((hasUpper || hasLower) && hasDigit) {
        return 2; // Moderate
    } else {
        return 1; // Weak
    }
}

// Function to display strength analysis
void displayStrengthAnalysis(int strength) {
    printf("🔒 Password Strength Analysis:\n");
    switch (strength) {
        case 4:
            printf("Wow! Your password is Very Strong! 🏆\n");
            printf("You've got all the right elements: Upper, Lower, Digit, Special!\n");
            break;
        case 3:
            printf("Great job! Your password is Strong! 💪\n");
            printf("You're almost there, remember to add a Special character for extra flair!\n");
            break;
        case 2:
            printf("Hmm, your password is Moderate. ⚖️\n");
            printf("Consider mixing in more character types to bolster its strength.\n");
            break;
        case 1:
            printf("Uh-oh! Your password is Weak! ⚠️\n");
            printf("Time to take action! Mix letters, numbers, and special characters for better security.\n");
            break;
        default:
            printf("Hmm, the password seems a tad too short. It’s like a tiny puppy in a big dog's world. 🐶\n");
    }
}

int main() {
    char password[MAX_LENGTH];

    printf("Welcome, brave soul! Are you ready to test your password? 🔑\n");
    printf("Please enter your password (max %d characters): ", MAX_LENGTH - 1);
    
    // Read user input
    fgets(password, MAX_LENGTH, stdin);
    
    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    // Evaluate the strength of the password
    int strength = passwordStrength(password);

    // Display results
    displayStrengthAnalysis(strength);

    printf("\nThank you for playing in the kingdom of Passwords! May your codes be ever secure! 🌟\n");

    return 0;
}