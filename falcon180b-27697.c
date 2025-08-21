//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int is_password_strong(char* password) {
    int length = strlen(password);
    if (length < 8) {
        printf("Password is too short.\n");
        return 0;
    }
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_number = 1;
        } else if (!isalnum(c)) {
            has_special_char = 1;
        }
    }
    if (!has_uppercase ||!has_lowercase ||!has_number ||!has_special_char) {
        printf("Password must have at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return 0;
    }
    printf("Password is strong.\n");
    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';
    if (is_password_strong(password)) {
        printf("Password accepted.\n");
    } else {
        printf("Password rejected.\n");
    }
    return 0;
}