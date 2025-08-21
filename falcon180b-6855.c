//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

#define LENGTH 8
#define UPPER 1
#define LOWER 2
#define NUMBER 4
#define SPECIAL 8

int main(void) {
    char password[LENGTH + 1];
    int strength = 0;

    // Prompt the user to enter a password
    printf("Enter a password: ");
    fgets(password, LENGTH + 1, stdin);

    // Remove the newline character
    password[strcspn(password, "\n")] = '\0';

    // Check if the password meets the minimum length requirement
    if (strlen(password) < LENGTH) {
        printf("Password must be at least %d characters long.\n", LENGTH);
        return 1;
    }

    // Check if the password contains uppercase letters
    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") > 0) {
        strength += UPPER;
    }

    // Check if the password contains lowercase letters
    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") > 0) {
        strength += LOWER;
    }

    // Check if the password contains numbers
    if (strspn(password, "0123456789") > 0) {
        strength += NUMBER;
    }

    // Check if the password contains special characters
    if (strspn(password, "!@#$%^&*()_+-=[]{}\\|;:'\",.<>/?") > 0) {
        strength += SPECIAL;
    }

    // Determine the strength of the password
    if (strength == 0) {
        printf("Password is very weak.\n");
    } else if (strength == 1) {
        printf("Password is weak.\n");
    } else if (strength == 2) {
        printf("Password is moderate.\n");
    } else if (strength == 3) {
        printf("Password is strong.\n");
    } else if (strength == 4) {
        printf("Password is very strong.\n");
    }

    return 0;
}