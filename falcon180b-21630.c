//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length, upper_case_count = 0, lower_case_count = 0, digit_count = 0, special_count = 0;

    // Prompt the user for a password
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);

    // Remove the newline character from the end of the password
    password[strcspn(password, "\n")] = '\0';

    // Check the length of the password
    length = strlen(password);

    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for upper case letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper_case_count++;
        }
    }

    // Check for lower case letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lower_case_count++;
        }
    }

    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit_count++;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_count++;
        }
    }

    // Print the results
    printf("Password strength: ");

    if (length <= 8) {
        printf("Very weak\n");
        return 1;
    } else if (length <= 12 && (upper_case_count > 0 || lower_case_count > 0 || digit_count > 0)) {
        printf("Weak\n");
        return 1;
    } else if (length <= 16 && (upper_case_count > 0 || lower_case_count > 0 || digit_count > 0 || special_count > 0)) {
        printf("Moderate\n");
        return 1;
    } else if (length > 16 && (upper_case_count > 0 || lower_case_count > 0 || digit_count > 0 || special_count > 0)) {
        printf("Strong\n");
        return 1;
    } else {
        printf("Very strong\n");
        return 1;
    }
}