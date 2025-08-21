//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define MIN_UPPER_CASE 1
#define MIN_LOWER_CASE 1
#define MIN_NUMBERS 1
#define MIN_SPECIAL_CHARS 1

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, upper_case_count, lower_case_count, number_count, special_char_count;
    char *error_message = "Invalid password\n";

    // Prompt the user for a password
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check password length
    if (length < MIN_PASSWORD_LENGTH) {
        printf("%s", error_message);
        return 1;
    }

    // Check for upper case letters
    upper_case_count = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper_case_count++;
        }
    }
    if (upper_case_count < MIN_UPPER_CASE) {
        printf("%s", error_message);
        return 1;
    }

    // Check for lower case letters
    lower_case_count = 0;
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lower_case_count++;
        }
    }
    if (lower_case_count < MIN_LOWER_CASE) {
        printf("%s", error_message);
        return 1;
    }

    // Check for numbers
    number_count = 0;
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number_count++;
        }
    }
    if (number_count < MIN_NUMBERS) {
        printf("%s", error_message);
        return 1;
    }

    // Check for special characters
    special_char_count = 0;
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_char_count++;
        }
    }
    if (special_char_count < MIN_SPECIAL_CHARS) {
        printf("%s", error_message);
        return 1;
    }

    // Password is valid
    printf("Password is valid\n");
    return 0;
}