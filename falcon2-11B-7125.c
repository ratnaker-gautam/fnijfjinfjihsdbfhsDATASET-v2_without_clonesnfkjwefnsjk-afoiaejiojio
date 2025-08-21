//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char* password) {
    // Check length of password
    if (strlen(password) < 8) {
        printf("Password is too short!\n");
        return 0;
    }

    // Check for uppercase letters
    int uppercase = 0;
    for (int i = 0; password[i]!= '\0'; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            uppercase++;
        }
    }
    if (uppercase < 1) {
        printf("Password does not contain uppercase letters!\n");
        return 0;
    }

    // Check for lowercase letters
    int lowercase = 0;
    for (int i = 0; password[i]!= '\0'; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            lowercase++;
        }
    }
    if (lowercase < 1) {
        printf("Password does not contain lowercase letters!\n");
        return 0;
    }

    // Check for numbers
    int numbers = 0;
    for (int i = 0; password[i]!= '\0'; i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            numbers++;
        }
    }
    if (numbers < 1) {
        printf("Password does not contain numbers!\n");
        return 0;
    }

    // Check for special characters
    int specialCharacters = 0;
    for (int i = 0; password[i]!= '\0'; i++) {
        if (password[i] == '!') {
            specialCharacters++;
        } else if (password[i] == '@') {
            specialCharacters++;
        } else if (password[i] == '#') {
            specialCharacters++;
        } else if (password[i] == '$') {
            specialCharacters++;
        } else if (password[i] == '%') {
            specialCharacters++;
        } else if (password[i] == '^') {
            specialCharacters++;
        } else if (password[i] == '&') {
            specialCharacters++;
        } else if (password[i] == '*') {
            specialCharacters++;
        } else if (password[i] == '(') {
            specialCharacters++;
        } else if (password[i] == ')') {
            specialCharacters++;
        } else if (password[i] == '~') {
            specialCharacters++;
        }
    }
    if (specialCharacters < 1) {
        printf("Password does not contain special characters!\n");
        return 0;
    }

    // Password is strong
    printf("Password is strong!\n");
    return 1;
}

// Function to check password strength for multiple passwords
int checkPasswordStrengthList(char** passwords, int numPasswords) {
    for (int i = 0; i < numPasswords; i++) {
        if (checkPasswordStrength(passwords[i]) == 0) {
            printf("Password is weak!\n");
        } else {
            printf("Password is strong!\n");
        }
    }
    return 1;
}

int main() {
    char* password1 = "Abc123!";
    char* password2 = "ABC123!";
    char* password3 = "abc123!";
    char* password4 = "ABCD123";
    char* password5 = "abc1234";
    char* password6 = "abcdefghijklmnopqrstuvwxyz";

    char* passwords[] = {password1, password2, password3, password4, password5, password6};
    int numPasswords = 6;

    if (checkPasswordStrengthList(passwords, numPasswords) == 1) {
        printf("All passwords are strong!\n");
    } else {
        printf("Some passwords are weak!\n");
    }

    return 0;
}