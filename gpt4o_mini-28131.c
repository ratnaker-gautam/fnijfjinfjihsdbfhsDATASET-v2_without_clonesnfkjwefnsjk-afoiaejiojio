//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

typedef struct {
    int has_lower;
    int has_upper;
    int has_digit;
    int has_special;
} PasswordCriteria;

void initialize_criteria(PasswordCriteria *criteria) {
    criteria->has_lower = 0;
    criteria->has_upper = 0;
    criteria->has_digit = 0;
    criteria->has_special = 0;
}

void check_password_strength(const char *password, PasswordCriteria *criteria) {
    int len = strlen(password);
    
    if (len < MIN_LENGTH) {
        printf("Password is too short. It must be at least %d characters long.\n", MIN_LENGTH);
        return;
    }

    if (len > MAX_LENGTH) {
        printf("Password is too long. It must be at most %d characters long.\n", MAX_LENGTH);
        return;
    }

    for (int i = 0; i < len; i++) {
        if (islower(password[i])) {
            criteria->has_lower = 1;
        } else if (isupper(password[i])) {
            criteria->has_upper = 1;
        } else if (isdigit(password[i])) {
            criteria->has_digit = 1;
        } else if (ispunct(password[i])) {
            criteria->has_special = 1;
        }
    }
}

void evaluate_strength(const PasswordCriteria *criteria) {
    int strength_score = criteria->has_lower + criteria->has_upper + criteria->has_digit + criteria->has_special;

    switch (strength_score) {
        case 0:
            printf("Password strength: Very Weak\n");
            break;
        case 1:
            printf("Password strength: Weak\n");
            break;
        case 2:
            printf("Password strength: Moderate\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        case 4:
            printf("Password strength: Very Strong\n");
            break;
        default:
            printf("Password strength: Undefined\n");
            break;
    }
}

int main() {
    char password[256];
    PasswordCriteria criteria;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password to check its strength:\n");

    // Using fgets to allow spaces, ensures it won't overflow
    if (fgets(password, sizeof(password), stdin) != NULL) {
        // Remove newline character that fgets captures
        password[strcspn(password, "\n")] = 0; 

        initialize_criteria(&criteria);
        check_password_strength(password, &criteria);
        evaluate_strength(&criteria);
    } else {
        printf("Error reading password input.\n");
    }

    printf("\nThank you for using the Password Strength Checker!\n");
    return 0;
}