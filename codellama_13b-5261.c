//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: random
/*
 * Password Strength Checker
 *
 * Checks the strength of a password and provides feedback
 * on its complexity.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int check_password_length(const char *password);
int check_password_lowercase(const char *password);
int check_password_uppercase(const char *password);
int check_password_number(const char *password);
int check_password_special(const char *password);

// Global variables
int password_length;
int password_lowercase;
int password_uppercase;
int password_number;
int password_special;

int main() {
    // Get the password from the user
    char password[100];
    printf("Enter your password: ");
    fgets(password, 100, stdin);

    // Remove the newline character
    password[strcspn(password, "\n")] = '\0';

    // Check the password length
    password_length = check_password_length(password);
    if (password_length == 0) {
        printf("Password length is too short!\n");
    } else if (password_length == 1) {
        printf("Password length is just right!\n");
    } else {
        printf("Password length is too long!\n");
    }

    // Check the password for lowercase characters
    password_lowercase = check_password_lowercase(password);
    if (password_lowercase == 0) {
        printf("Password does not contain any lowercase characters!\n");
    } else if (password_lowercase == 1) {
        printf("Password contains one lowercase character!\n");
    } else {
        printf("Password contains more than one lowercase character!\n");
    }

    // Check the password for uppercase characters
    password_uppercase = check_password_uppercase(password);
    if (password_uppercase == 0) {
        printf("Password does not contain any uppercase characters!\n");
    } else if (password_uppercase == 1) {
        printf("Password contains one uppercase character!\n");
    } else {
        printf("Password contains more than one uppercase character!\n");
    }

    // Check the password for numbers
    password_number = check_password_number(password);
    if (password_number == 0) {
        printf("Password does not contain any numbers!\n");
    } else if (password_number == 1) {
        printf("Password contains one number!\n");
    } else {
        printf("Password contains more than one number!\n");
    }

    // Check the password for special characters
    password_special = check_password_special(password);
    if (password_special == 0) {
        printf("Password does not contain any special characters!\n");
    } else if (password_special == 1) {
        printf("Password contains one special character!\n");
    } else {
        printf("Password contains more than one special character!\n");
    }

    // Check the overall password strength
    if (password_length == 0 || password_lowercase == 0 || password_uppercase == 0 || password_number == 0 || password_special == 0) {
        printf("Password is weak!\n");
    } else {
        printf("Password is strong!\n");
    }

    return 0;
}

int check_password_length(const char *password) {
    int length = strlen(password);
    if (length < 8) {
        return 0;
    } else if (length >= 8 && length <= 12) {
        return 1;
    } else {
        return 2;
    }
}

int check_password_lowercase(const char *password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    } else if (count == 1) {
        return 1;
    } else {
        return 2;
    }
}

int check_password_uppercase(const char *password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    } else if (count == 1) {
        return 1;
    } else {
        return 2;
    }
}

int check_password_number(const char *password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    } else if (count == 1) {
        return 1;
    } else {
        return 2;
    }
}

int check_password_special(const char *password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    } else if (count == 1) {
        return 1;
    } else {
        return 2;
    }
}