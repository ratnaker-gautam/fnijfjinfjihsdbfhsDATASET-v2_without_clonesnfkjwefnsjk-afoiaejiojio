//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

bool hasLowerCase(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) 
            return true;
    }
    return false;
}

bool hasUpperCase(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) 
            return true;
    }
    return false;
}

bool hasDigit(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) 
            return true;
    }
    return false;
}

bool hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\"\\|,.<>?/`~";
    for (int i = 0; password[i]; i++) {
        if (strchr(specialChars, password[i])) 
            return true;
    }
    return false;
}

bool isLengthValid(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

void romanticMessage() {
    printf("\nAh, my dear user, let us embark on a journey to find the strength of your password,\n");
    printf("A sacred promise between your secrets and the vastness of the digital world.\n");
    printf("For a password is more than mere letters and numbers; it is a symbol, a shield,\n");
    printf("A garland of characters that holds your love letters and cherished dreams closely.\n");
    printf("\nIn this ever-changing realm, let us evaluate the strength of your chosen guardian.\n");
}

void passwordStrengthChecker(const char *password) {
    romanticMessage();
    
    if (!isLengthValid(password)) {
        printf("Alas, your password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    bool lowercase = hasLowerCase(password);
    bool uppercase = hasUpperCase(password);
    bool digit = hasDigit(password);
    bool specialChar = hasSpecialChar(password);

    int strength = lowercase + uppercase + digit + specialChar;

    printf("Your password holds a wondrous blend of:\n");
    printf("- Lowercase letters: %s\n", lowercase ? "✓" : "✗");
    printf("- Uppercase letters: %s\n", uppercase ? "✓" : "✗");
    printf("- Digits: %s\n", digit ? "✓" : "✗");
    printf("- Special characters: %s\n", specialChar ? "✓" : "✗");

    switch (strength) {
        case 0:
        case 1:
            printf("Oh dear, your password is fragile, as delicate as a whisper in the night.\n");
            break;
        case 2:
            printf("Your password is average, a gentle breeze passing through the trees.\n");
            break;
        case 3:
            printf("A strong password, like a sturdy bridge over a flowing river, protects your heart.\n");
            break;
        case 4:
            printf("Ah, a robust password! A fortress built with the finest stones of security.\n");
            break;
        default:
            printf("Unrecognized strength, but your love for security shines bright!\n");
    }
    printf("\nCherish this password, as it holds your deepest secrets and desires, \n");
    printf("And may it guard you well as you roam through the digital garden of life.\n");
}

int main() {
    char password[100];

    printf("Dear user, I implore you to whisper your desired password into the ether:\n");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if it exists
    password[strcspn(password, "\n")] = 0;

    passwordStrengthChecker(password);
    return 0;
}