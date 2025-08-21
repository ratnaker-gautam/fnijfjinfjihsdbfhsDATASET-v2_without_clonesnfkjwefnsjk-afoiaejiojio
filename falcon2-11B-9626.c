//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: distributed
#include <stdio.h>
#include <string.h>

int main() {
    char password[100];
    int length = 0;
    int num_lowercase = 0;
    int num_uppercase = 0;
    int num_digits = 0;
    int num_special = 0;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    length = strlen(password);

    // Check for length
    if (length < 8 || length > 32) {
        printf("Password length must be between 8 and 32 characters.\n");
        return 0;
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (isalpha(password[i]) && islower(password[i])) {
            num_lowercase++;
        }
    }

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isalpha(password[i]) && isupper(password[i])) {
            num_uppercase++;
        }
    }

    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            num_digits++;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            num_special++;
        }
    }

    // Check for password strength
    if (num_lowercase > 0 && num_uppercase > 0 && num_digits > 0 && num_special > 0) {
        printf("Password strength: Strong\n");
    } else if (num_lowercase > 0 && num_uppercase > 0 && num_digits > 0) {
        printf("Password strength: Weak\n");
    } else if (num_lowercase > 0 && num_uppercase > 0 && num_special > 0) {
        printf("Password strength: Moderate\n");
    } else if (num_lowercase > 0 && num_digits > 0 && num_special > 0) {
        printf("Password strength: Moderate\n");
    } else if (num_lowercase > 0 && num_uppercase > 0 && num_special > 0) {
        printf("Password strength: Weak\n");
    } else {
        printf("Password strength: Very Weak\n");
    }

    return 0;
}