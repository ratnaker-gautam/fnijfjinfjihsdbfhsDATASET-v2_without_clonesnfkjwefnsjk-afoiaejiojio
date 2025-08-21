//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void displayStrength(int strength) {
    if (strength < 2) {
        printf("Oh, alas! Your password is weak as a summer's day!\n");
    } else if (strength < 4) {
        printf("Aye, 'tis fair, your password stands, but could be stronger, dear heart!\n");
    } else {
        printf("Huzzah! Thy password is strong, like the bond of pure love!\n");
    }
}

int checkPasswordStrength(char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    char specialChars[] = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    
    // Condition for minimum length
    if (length < 8) {
        printf("Dear heart, your password must be at least 8 characters long.\n");
        return 0;
    }
    
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) hasUpper = 1;
        else if (islower(password[i])) hasLower = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else if (strchr(specialChars, password[i])) hasSpecial = 1;
    }
    
    // Calculate strength
    int strength = hasUpper + hasLower + hasDigit + hasSpecial;
    
    return strength;
}

void poetics() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two households, both alike in dignity,\n");
    printf("Must ensure their keys with great security.\n");
    printf("For passwords guard the heart's dear love,\n");
    printf("So let us check and strengthen them, oh dove!\n");
}

int main() {
    char password[MAX_LEN];

    poetics();
    
    printf("Enter your password to be loved or scorned:\n");
    fgets(password, MAX_LEN, stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    int strength = checkPasswordStrength(password);
    
    if (strength) {
        printf("Thy password strength is measured thus: %d\n", strength);
        displayStrength(strength);
    } else {
        printf("Lo! Thy password hath failed the test!\n");
    }
    
    return 0;
}