//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int is_strong_password(const char *password);
void print_password_strength(int strength);

int main() {
    char password[MAX_LENGTH + 1]; // +1 for the null terminator
    int strength;

    printf("Enter a password (8 to 20 characters): ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character if present

    strength = is_strong_password(password);
    print_password_strength(strength);

    return 0;
}

int is_strong_password(const char *password) {
    int length = strlen(password);
    int has_lower = 0, has_upper = 0, has_digit = 0, has_special = 0;

    // Check if length is valid
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0; // Invalid length
    }

    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lower = 1;
        } else if (isupper(password[i])) {
            has_upper = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    // Calculate strength based on character types present
    int strength = 0;
    strength += (has_lower) ? 1 : 0;
    strength += (has_upper) ? 1 : 0;
    strength += (has_digit) ? 1 : 0;
    strength += (has_special) ? 1 : 0;

    return strength;
}

void print_password_strength(int strength) {
    switch (strength) {
        case 0:
            printf("Password is too weak: Please follow the length requirements and use a mix of characters.\n");
            break;
        case 1:
            printf("Password strength: Very Weak\n");
            break;
        case 2:
            printf("Password strength: Weak\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        case 4:
            printf("Password strength: Very Strong\n");
            break;
        default:
            printf("Unexpected password strength value.\n");
    }
}