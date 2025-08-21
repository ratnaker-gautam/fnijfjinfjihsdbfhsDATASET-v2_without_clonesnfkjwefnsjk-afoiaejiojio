//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i;
    double score = 0;

    // Get the password from the user
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check the length of the password
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for uppercase letters
    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 0) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letters
    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") == 0) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for digits
    if (strspn(password, "0123456789") == 0) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    // Check for special characters
    if (strspn(password, "!@#$%^&*()_+-=[]{}\\|;:'\",.<>/?") == 0) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Calculate the score of the password
    for (i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            score += 1;
        } else if (isdigit(password[i])) {
            score += 1;
        } else {
            score += 2;
        }
    }

    // Print the score of the password
    printf("The password strength is: %.2f\n", score / length);

    return 0;
}