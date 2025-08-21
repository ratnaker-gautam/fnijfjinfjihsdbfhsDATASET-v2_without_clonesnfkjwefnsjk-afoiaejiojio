//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: enthusiastic
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define LENGTH 8

int main() {
    char password[LENGTH];
    printf("Enter your password: ");
    fgets(password, LENGTH, stdin);
    int score = 0;

    // Check for length
    if (strlen(password) < LENGTH) {
        printf("Password must be at least %d characters long.\n", LENGTH);
        return 1;
    }

    // Check for uppercase letter
    if (!isupper(password[0])) {
        printf("Password must start with an uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letter
    if (!islower(password[1])) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for digit
    if (!isdigit(password[2])) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    // Check for special character
    if (!isalpha(password[3])) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Check for complexity
    if (strlen(password) == LENGTH) {
        score += 1;
    }
    if (isupper(password[0]) && islower(password[1]) && isdigit(password[2]) && isalpha(password[3])) {
        score += 1;
    }
    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") >= 2) {
        score += 1;
    }
    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") >= 2) {
        score += 1;
    }
    if (strspn(password, "0123456789") >= 2) {
        score += 1;
    }
    if (strspn(password, "!@#$%^&*()_+-=[]{}\\|;':\",.<>?") >= 2) {
        score += 1;
    }

    // Print score
    if (score < 2) {
        printf("Password is weak.\n");
    } else if (score < 4) {
        printf("Password is moderate.\n");
    } else {
        printf("Password is strong.\n");
    }

    return 0;
}