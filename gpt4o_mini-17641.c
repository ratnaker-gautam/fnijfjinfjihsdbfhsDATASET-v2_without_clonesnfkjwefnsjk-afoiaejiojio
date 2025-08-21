//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

void displayLoveMessage() {
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("     ♥ Password Strength ♥    \n");
    printf("   A Love Story of Security   \n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
}

bool hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

bool hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

bool hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

bool hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return true;
        }
        password++;
    }
    return false;
}

int passwordStrength(const char *password) {
    int score = 0;

    if (strlen(password) >= 8) {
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

void interpretStrength(int score) {
    switch (score) {
        case 1:
            printf("Your password is weak, my dearest! 💔\n");
            printf("Consider adding more characters and some romance!\n");
            break;
        case 2:
            printf("Your password is fair, like a budding romance. 🌹\n");
            printf("Mix in some special characters, for a passionate embrace!\n");
            break;
        case 3:
            printf("Your password is strong, like a love that ages beautifully. 💖\n");
            printf("Maybe add a hint of mystery with a special character!\n");
            break;
        case 4:
            printf("Your password is very strong, much like an unbreakable bond. 🔒💞\n");
            printf("Truly, it shall keep the secrets of your heart safe!\n");
            break;
        case 5:
            printf("Ah, your password is extraordinary! A timeless love! 💘\n");
            printf("With this strength, your secrets are as secure as your heart.\n");
            break;
        default:
            printf("Error in evaluating strength, love! 💔\n");
            break;
    }
}

int main() {
    displayLoveMessage();
    
    char password[256];
    printf("Enter your password, sweetheart: ");
    scanf("%255s", password);

    int strengthScore = passwordStrength(password);
    interpretStrength(strengthScore);

    printf("Stay safe, my love, and remember: security is essential in any relationship!\n");

    return 0;
}