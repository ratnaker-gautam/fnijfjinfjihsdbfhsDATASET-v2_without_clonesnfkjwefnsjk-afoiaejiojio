//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>

#define PASSWORD_LEN 20
#define MIN_LEN 8
#define MAX_LEN 30

int check_password_strength(char *password) {
    int strength = 0;

    // Check for length
    if (strlen(password) >= MIN_LEN && strlen(password) <= MAX_LEN) {
        strength++;
    }

    // Check for uppercase letters
    if (strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") != NULL) {
        strength++;
    }

    // Check for lowercase letters
    if (strpbrk(password, "abcdefghijklmnopqrstuvwxyz") != NULL) {
        strength++;
    }

    // Check for numbers
    if (strpbrk(password, "0123456789") != NULL) {
        strength++;
    }

    // Check for special characters
    if (strpbrk(password, "!@#$%^&*()-_=+[]{}|;:,./<>?") != NULL) {
        strength++;
    }

    return strength;
}

int main() {
    char password[PASSWORD_LEN];
    int strength;

    printf("Enter password: ");
    fgets(password, PASSWORD_LEN, stdin);

    strength = check_password_strength(password);

    switch (strength) {
        case 0:
            printf("Password is too weak\n");
            break;
        case 1:
            printf("Password is weak\n");
            break;
        case 2:
            printf("Password is fair\n");
            break;
        case 3:
            printf("Password is strong\n");
            break;
        case 4:
            printf("Password is very strong\n");
            break;
        default:
            printf("Invalid password\n");
            break;
    }

    return 0;
}