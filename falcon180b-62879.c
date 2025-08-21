//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 1024

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;

    // Prompt user for password
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check password length
    if (length < 8 || length > 64) {
        printf("Password length should be between 8 and 64 characters.\n");
        return 1;
    }

    // Check for special characters
    if (!strpbrk(password, "!@#$%^&*()_+-=[]{}|;:,.<>/?`~")) {
        printf("Password should contain at least one special character.\n");
        return 1;
    }

    // Check for uppercase letters
    if (!strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ")) {
        printf("Password should contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letters
    if (!strspn(password, "abcdefghijklmnopqrstuvwxyz")) {
        printf("Password should contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for numbers
    if (!strspn(password, "0123456789")) {
        printf("Password should contain at least one number.\n");
        return 1;
    }

    // Check for consecutive characters
    char *p = password;
    while (*p) {
        if (*p == *p + 1) {
            printf("Password should not contain consecutive characters.\n");
            return 1;
        }
        p++;
    }

    // Check for dictionary words
    FILE *dict = fopen("dictionary.txt", "r");
    if (!dict) {
        printf("Error opening dictionary file.\n");
        return 1;
    }
    char dictWord[MAX_PASSWORD_LENGTH];
    while (fscanf(dict, "%s", dictWord)!= EOF) {
        if (strstr(password, dictWord)) {
            printf("Password should not contain dictionary words.\n");
            fclose(dict);
            return 1;
        }
    }
    fclose(dict);

    printf("Password is strong.\n");
    return 0;
}