//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

void revealPasswordStrength(int length, int upper, int lower, int digits, int special) {
    if (length < 8) {
        printf("Alas! Your password lacks the necessary length. A minimum of 8 characters is required for a robust defense, my dear Watson.\n");
        return;
    }

    int criteria_met = 0;

    if (upper) criteria_met++;
    if (lower) criteria_met++;
    if (digits) criteria_met++;
    if (special) criteria_met++;

    switch (criteria_met) {
        case 1:
            printf("Your password is as feeble as a shadow in the fog. Consider fortifying it with greater variety!\n");
            break;
        case 2:
            printf("A fair attempt, Watson! However, it still needs more diversity to stand strong against the attacks of devious villains!\n");
            break;
        case 3:
            printf("A commendable password indeed! It displays a decent level of strength. Yet, there remains room for improvement.\n");
            break;
        case 4:
            printf("Remarkable, my dear friend! Your password shines with the brilliance of a thousand diamonds, ready to withstand the darkest adversities!\n");
            break;
        default:
            printf("A most curious password! It's shrouded in mystery. Let's hope it holds up against the perils of the internet world.\n");
            break;
    }
}

void identifyCharacterTypes(const char *password, int *upper, int *lower, int *digits, int *special) {
    int len = strlen(password);
    for (int i = 0; i < len; i++) {
        if (isupper(password[i])) (*upper)++;
        else if (islower(password[i])) (*lower)++;
        else if (isdigit(password[i])) (*digits)++;
        else (*special)++;
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int upper = 0, lower = 0, digits = 0, special = 0;

    printf("Enter your password (less than %d characters): ", MAX_PASSWORD_LENGTH);
    fgets(password, sizeof(password), stdin);

    // Remove newline character if it exists
    password[strcspn(password, "\n")] = 0;

    int length = strlen(password);
    identifyCharacterTypes(password, &upper, &lower, &digits, &special);

    printf("\nInspector Holmes is on the case! Analyzing your password...\n");
    printf("Length: %d\n", length);
    printf("Uppercase Letters: %d\n", upper);
    printf("Lowercase Letters: %d\n", lower);
    printf("Digits: %d\n", digits);
    printf("Special Characters: %d\n", special);

    revealPasswordStrength(length, upper, lower, digits, special);

    return 0;
}