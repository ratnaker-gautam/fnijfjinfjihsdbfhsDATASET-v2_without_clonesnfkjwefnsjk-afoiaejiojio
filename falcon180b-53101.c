//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1024 // Maximum length of password

int main() {
    char password[MAX_LENGTH]; // Declare a character array to store password
    int length; // Declare an integer to store the length of password

    // Prompt the user to enter a password
    printf("Enter a password: ");

    // Read the password from the user
    fgets(password, MAX_LENGTH, stdin);

    // Remove the newline character at the end of the password
    password[strcspn(password, "\n")] = '\0';

    // Get the length of the password
    length = strlen(password);

    // Check if the password is empty
    if (length == 0) {
        printf("Password is empty.\n");
        return 1;
    }

    // Check if the password contains only alphanumeric characters
    int contains_special_chars = 0;
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            contains_special_chars = 1;
            break;
        }
    }

    // Check if the password contains both uppercase and lowercase letters
    int contains_uppercase = 0;
    int contains_lowercase = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            contains_uppercase = 1;
        } else if (islower(password[i])) {
            contains_lowercase = 1;
        }
    }

    // Check if the password contains both letters and numbers
    int contains_letters_and_numbers = 0;
    for (int i = 0; i < length; i++) {
        if (isalpha(password[i]) || isdigit(password[i])) {
            contains_letters_and_numbers = 1;
            break;
        }
    }

    // Check if the password is long enough
    int is_long_enough = 0;
    if (length >= 8) {
        is_long_enough = 1;
    }

    // Print the results
    if (contains_special_chars && contains_uppercase && contains_lowercase && contains_letters_and_numbers && is_long_enough) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}