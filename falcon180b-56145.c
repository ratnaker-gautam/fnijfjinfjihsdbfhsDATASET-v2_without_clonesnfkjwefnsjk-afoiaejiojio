//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8

// Function to check if the password meets the required criteria
int check_password_strength(char *password) {
    int length = strlen(password);
    int uppercase_count = 0;
    int lowercase_count = 0;
    int number_count = 0;
    int special_count = 0;

    // Check if the password is at least 8 characters long
    if (length < MIN_PASSWORD_LENGTH) {
        return 0;
    }

    // Check if the password contains at least one uppercase letter
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        }
    }

    // Check if the password contains at least one lowercase letter
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase_count++;
        }
    }

    // Check if the password contains at least one number
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number_count++;
        }
    }

    // Check if the password contains at least one special character
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_count++;
        }
    }

    // If the password meets all the criteria, return 1
    if (uppercase_count && lowercase_count && number_count && special_count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));
    int num_passwords = rand() % 5 + 1; // Generate a random number of passwords to check

    for (int i = 0; i < num_passwords; i++) {
        char password[MAX_PASSWORD_LENGTH];

        // Generate a random password
        for (int j = 0; j < MAX_PASSWORD_LENGTH; j++) {
            password[j] = rand() % 26 + 'a';
        }

        // Check the strength of the password
        if (check_password_strength(password)) {
            printf("Password %d is strong!\n", i+1);
        } else {
            printf("Password %d is weak.\n", i+1);
        }
    }

    return 0;
}