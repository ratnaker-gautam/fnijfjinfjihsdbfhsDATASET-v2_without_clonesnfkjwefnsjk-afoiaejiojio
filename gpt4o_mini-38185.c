//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password)) return 1;
        password++;
    }
    return 0;
}

int hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password)) return 1;
        password++;
    }
    return 0;
}

int hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) return 1;
        password++;
    }
    return 0;
}

int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_+=<>?{}[]|~`";
    while (*password) {
        if (strchr(specialChars, *password)) return 1;
        password++;
    }
    return 0;
}

int passwordStrength(const char *password) {
    int length = strlen(password);
    int strength = 0;

    if (length >= 8) strength++; // Length criteria
    if (hasUpperCase(password)) strength++; // Uppercase criteria
    if (hasLowerCase(password)) strength++; // Lowercase criteria
    if (hasDigit(password)) strength++; // Digit criteria
    if (hasSpecialChar(password)) strength++; // Special character criteria

    return strength;
}

void strengthMessage(int strength) {
    if (strength < 2) {
        printf("Oh my dearest, your password lacks romance. It's too weak, like a delicate flower in a storm.\n");
    } else if (strength == 2) {
        printf("Your password is like a soft whisper, sweet yet lacking the thrill of passion.\n");
    } else if (strength == 3) {
        printf("Ah! Your password twinkles like the stars in the night sky, holding a promise of adventure.\n");
    } else if (strength == 4) {
        printf("Your password is a serenade of security, a beautiful melody that shields your heart.\n");
    } else {
        printf("Incredible! Your password is a fortress, an enchanting spell guarding your most precious secrets!\n");
    }
}

int main() {
    char password[256];

    printf("Enter the sacred password that holds your secrets: ");
    scanf("%255s", password);

    int strength = passwordStrength(password);
    strengthMessage(strength);
    
    printf("With love, remember to cherish your secrets and protect them well.\n");

    return 0;
}