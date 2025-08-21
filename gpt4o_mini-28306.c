//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

typedef struct {
    int length;
    int upperCase;
    int lowerCase;
    int digits;
    int specialChars;
} PasswordStats;

void analyzePassword(const char *password, PasswordStats *stats) {
    stats->length = strlen(password);
    stats->upperCase = stats->lowerCase = stats->digits = stats->specialChars = 0;

    for (int i = 0; i < stats->length; i++) {
        if (isupper(password[i])) {
            stats->upperCase++;
        } else if (islower(password[i])) {
            stats->lowerCase++;
        } else if (isdigit(password[i])) {
            stats->digits++;
        } else if (ispunct(password[i])) {
            stats->specialChars++;
        }
    }
}

double calculateEntropy(const PasswordStats *stats) {
    int totalTypes = 0;
    if (stats->upperCase > 0) totalTypes++;
    if (stats->lowerCase > 0) totalTypes++;
    if (stats->digits > 0) totalTypes++;
    if (stats->specialChars > 0) totalTypes++;

    if (totalTypes == 0) return 0.0;

    double entropy = stats->length * log2(totalTypes);
    return entropy;
}

const char* assessStrength(double entropy) {
    if (entropy < 28) return "Weak";
    else if (entropy < 40) return "Moderate";
    else if (entropy < 60) return "Strong";
    else return "Very Strong";
}

void printPasswordStats(const PasswordStats *stats, double entropy, const char *strength) {
    printf("Password Length: %d\n", stats->length);
    printf("Uppercase Letters: %d\n", stats->upperCase);
    printf("Lowercase Letters: %d\n", stats->lowerCase);
    printf("Digits: %d\n", stats->digits);
    printf("Special Characters: %d\n", stats->specialChars);
    printf("Calculated Entropy: %.2f\n", entropy);
    printf("Password Strength: %s\n", strength);
}

int main() {
    char password[MAX_LENGTH];
    PasswordStats stats;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = 0; // Trim newline

    analyzePassword(password, &stats);
    double entropy = calculateEntropy(&stats);
    const char *strength = assessStrength(entropy);
    printPasswordStats(&stats, entropy, strength);

    return 0;
}