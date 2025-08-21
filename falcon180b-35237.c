//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

// Define the strength checking function
int check_strength(char *password) {
    int length = strlen(password);
    int upper = 0, lower = 0, digit = 0, special = 0;
    int has_three_groups = 0;

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lower = 1;
            break;
        }
    }

    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit = 1;
            break;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special = 1;
            break;
        }
    }

    // Check if the password has at least three different groups of characters
    if (upper + lower + digit + special >= 3) {
        has_three_groups = 1;
    }

    // Determine the strength of the password
    int strength = 0;
    if (length >= 8) {
        strength++;
    }
    if (upper + lower >= 2) {
        strength++;
    }
    if (digit + special >= 2) {
        strength++;
    }
    if (has_three_groups) {
        strength++;
    }

    return strength;
}

// Define the main function
int main() {
    char password[100];

    // Prompt the user for a password
    printf("Enter a password: ");
    fgets(password, 100, stdin);

    // Remove the newline character from the password string
    password[strcspn(password, "\n")] = '\0';

    // Check the strength of the password
    int strength = check_strength(password);

    // Print the strength of the password
    printf("Password strength: %d\n", strength);

    return 0;
}