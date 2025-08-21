//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int is_valid_password(char *password) {
    int length = strlen(password);
    if (length < 8) {
        printf("Password is too short. Please enter a password with at least 8 characters.\n");
        return 0;
    }
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalnum(password[i])) {
            has_special = 1;
        }
    }
    if (!has_uppercase) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }
    if (!has_lowercase) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }
    if (!has_number) {
        printf("Password must contain at least one number.\n");
        return 0;
    }
    if (!has_special) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }
    printf("Password is strong.\n");
    return 1;
}

int main() {
    char password[MAX_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';
    int result = is_valid_password(password);
    if (result) {
        printf("Password Strength: Strong\n");
    }
    return 0;
}