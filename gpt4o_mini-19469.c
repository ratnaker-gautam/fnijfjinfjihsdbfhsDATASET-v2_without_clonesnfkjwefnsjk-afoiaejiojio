//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void print_welcome_message() {
    printf("🌟 Welcome to the Password Strength Checker! 🌟\n");
    printf("Let's make your password shine like a star!\n");
    printf("Please enter your password (up to %d characters):\n", MAX_LENGTH);
}

void print_strength_message(int strength) {
    switch (strength) {
        case 0:
            printf("🎈 Your password is very weak! Try to make it longer and more complex.\n");
            break;
        case 1:
            printf("💪 Your password is weak. Let's jazz it up a bit!\n");
            break;
        case 2:
            printf("😊 Your password is moderate. It's on the right track!\n");
            break;
        case 3:
            printf("🎉 Your password is strong! Great job!\n");
            break;
        case 4:
            printf("🔥 Wow! Your password is very strong! You're a security superhero!\n");
            break;
        default:
            printf("🤔 Unknown password strength!\n");
            break;
    }
}

int evaluate_password_strength(const char* password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    if (length < 8) {
        return 0; // Very weak
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else has_special = 1; // Special symbol detected
    }

    // Determine strength based on characteristics
    int strength = 0;
    if (length >= 8) strength++;
    if (has_upper) strength++;
    if (has_lower) strength++;
    if (has_digit) strength++;
    if (has_special) strength++;

    return strength;
}

int main() {
    char password[MAX_LENGTH];

    print_welcome_message();
    if (fgets(password, sizeof(password), stdin) != NULL) {
        // Remove newline character from the string
        password[strcspn(password, "\n")] = 0;

        int strength = evaluate_password_strength(password);
        print_strength_message(strength);
    } else {
        printf("🚫 Oops! Something went wrong while reading your password.\n");
    }

    printf("Thank you for using the Password Strength Checker! 🌈\n");
    return 0;
}