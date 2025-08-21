//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int main(void) {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int i, j;
    int upper_case_count = 0;
    int lower_case_count = 0;
    int digit_count = 0;
    int special_character_count = 0;
    int total_strength = 0;

    // Get password from user
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for special characters
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_character_count++;
        }
    }

    // Check for upper case letters
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper_case_count++;
        }
    }

    // Check for lower case letters
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            lower_case_count++;
        }
    }

    // Check for digits
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit_count++;
        }
    }

    // Calculate total password strength
    total_strength = (upper_case_count + lower_case_count + digit_count + special_character_count) * length;

    // Print password strength
    printf("Password strength: %d\n", total_strength);

    return 0;
}