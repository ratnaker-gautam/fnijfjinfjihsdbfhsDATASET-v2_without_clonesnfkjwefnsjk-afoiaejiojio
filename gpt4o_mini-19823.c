//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAXPasswordLength 100

double calculateEntropy(const char *password) {
    int length = strlen(password);
    if (length == 0) return 0;

    int charCounts[128] = {0}; // Assuming ASCII characters
    for (int i = 0; i < length; i++) {
        charCounts[(unsigned char)password[i]]++;
    }

    double entropy = 0;
    for (int i = 0; i < 128; i++) {
        if (charCounts[i] > 0) {
            double p_i = (double)charCounts[i] / length;
            entropy -= p_i * log2(p_i);
        }
    }

    return entropy;
}

void assessStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) hasUpper = 1;
        else if (islower(password[i])) hasLower = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else hasSpecial = 1;
    }

    double entropy = calculateEntropy(password);

    printf("\nPassword Strength Assessment:\n");
    printf("Length: %d characters\n", length);
    printf("Entropy: %.2f bits\n", entropy);
    printf("Contains Uppercase: %s\n", hasUpper ? "Yes" : "No");
    printf("Contains Lowercase: %s\n", hasLower ? "Yes" : "No");
    printf("Contains Digits: %s\n", hasDigit ? "Yes" : "No");
    printf("Contains Special Characters: %s\n", hasSpecial ? "Yes" : "No");

    int strengthScore = hasUpper + hasLower + hasDigit + hasSpecial;

    if (length >= 12 && strengthScore == 4) {
        printf("Password is STRONG.\n");
    } else if (length >= 8 && strengthScore >= 3) {
        printf("Password is MEDIUM.\n");
    } else {
        printf("Password is WEAK.\n");
    }
}

int main() {
    char password[MAXPasswordLength];

    printf("Enter a password to assess its strength: ");
    if (fgets(password, MAXPasswordLength, stdin) != NULL) {
        // Remove newline character if it exists
        password[strcspn(password, "\n")] = 0;
        assessStrength(password);
    } else {
        printf("Error reading the password.\n");
    }

    return 0;
}