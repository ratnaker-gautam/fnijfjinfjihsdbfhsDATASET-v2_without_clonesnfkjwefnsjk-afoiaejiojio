//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int is_strong_password(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0, length = strlen(password);

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (ispunct(password[i])) has_special = 1;
    }

    if (!has_upper) {
        printf("Password must contain at least one uppercase letter.\n");
    }
    if (!has_lower) {
        printf("Password must contain at least one lowercase letter.\n");
    }
    if (!has_digit) {
        printf("Password must contain at least one digit.\n");
    }
    if (!has_special) {
        printf("Password must contain at least one special character.\n");
    }

    return has_upper && has_lower && has_digit && has_special;
}

void get_password() {
    char password[100];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;  // Remove newline character

    if (is_strong_password(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak. Please try again.\n");
    }
}

int main() {
    char choice;

    printf("Welcome to the Password Strength Checker!\n\n");
    
    do {
        get_password();
        printf("\nDo you want to check another password? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear the input buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Password Strength Checker. Goodbye!\n");
    return 0;
}