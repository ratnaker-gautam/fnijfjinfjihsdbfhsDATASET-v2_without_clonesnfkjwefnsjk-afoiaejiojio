//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, complexity = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    length = strlen(password);

    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    if (strpbrk(password, "0123456789") == NULL) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    if (strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == NULL) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    if (strpbrk(password, "abcdefghijklmnopqrstuvwxyz") == NULL) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    if (strpbrk(password, "!@#$%^&*()") == NULL) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    complexity += length >= 12? 1 : 0;
    complexity += strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ")!= NULL? 1 : 0;
    complexity += strpbrk(password, "abcdefghijklmnopqrstuvwxyz")!= NULL? 1 : 0;
    complexity += strpbrk(password, "0123456789")!= NULL? 1 : 0;
    complexity += strpbrk(password, "!@#$%^&*()")!= NULL? 1 : 0;

    printf("Password strength: ");

    if (complexity == 0) {
        printf("Very Weak\n");
    } else if (complexity == 1) {
        printf("Weak\n");
    } else if (complexity == 2) {
        printf("Moderate\n");
    } else if (complexity == 3) {
        printf("Strong\n");
    } else if (complexity == 4) {
        printf("Very Strong\n");
    }

    return 0;
}