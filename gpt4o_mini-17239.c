//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

typedef struct PasswordStrength {
    int length;
    int upperCase;
    int lowerCase;
    int digits;
    int specialChars;
} PasswordStrength;

void init_strength(PasswordStrength *strength) {
    strength->length = 0;
    strength->upperCase = 0;
    strength->lowerCase = 0;
    strength->digits = 0;
    strength->specialChars = 0;
}

void calculate_strength(const char *password, PasswordStrength *strength) {
    int len = strlen(password);
    strength->length = len;
    
    for (int i = 0; i < len; i++) {
        if (isupper(password[i])) {
            strength->upperCase++;
        } else if (islower(password[i])) {
            strength->lowerCase++;
        } else if (isdigit(password[i])) {
            strength->digits++;
        } else {
            strength->specialChars++;
        }
    }
}

const char* evaluate_strength(const PasswordStrength *strength) {
    int score = 0;

    // Increment score based on criteria
    if (strength->length >= MIN_LENGTH && strength->length <= MAX_LENGTH) {
        score++;
    }
    if (strength->upperCase > 0) {
        score++;
    }
    if (strength->lowerCase > 0) {
        score++;
    }
    if (strength->digits > 0) {
        score++;
    }
    if (strength->specialChars > 0) {
        score++;
    }

    // Evaluate the strength based on total score
    switch(score) {
        case 0:
        case 1:
            return "Very Weak";
        case 2:
            return "Weak";
        case 3:
            return "Moderate";
        case 4:
            return "Strong";
        case 5:
            return "Very Strong";
        default:
            return "Invalid Strength";
    }
}

void print_strength_report(const char *password) {
    PasswordStrength strength;
    init_strength(&strength);
    calculate_strength(password, &strength);
    
    printf("Password Analysis:\n");
    printf("------------------------\n");
    printf("Length: %d\n", strength.length);
    printf("Uppercase Letters: %d\n", strength.upperCase);
    printf("Lowercase Letters: %d\n", strength.lowerCase);
    printf("Digits: %d\n", strength.digits);
    printf("Special Characters: %d\n", strength.specialChars);
    printf("Overall Strength: %s\n", evaluate_strength(&strength));
}

int main() {
    char password[256];

    printf("Enter a password to evaluate its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;
    
    // Check length constraint before proceeding
    if (strlen(password) > MAX_LENGTH) {
        printf("Password is too long! Maximum length is %d characters.\n", MAX_LENGTH);
        return 1;
    }
    
    print_strength_report(password);
    return 0;
}