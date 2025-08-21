//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: retro
#include <stdio.h>
#include <string.h>

void is_strong_password(char* password) {
    int length = strlen(password);
    int i;
    int count_numbers = 0;
    int count_special_chars = 0;
    int count_uppercase = 0;
    int count_lowercase = 0;

    for (i = 0; i < length; i++) {
        if (password[i] >= 48 && password[i] <= 57) {
            count_numbers++;
        } else if (password[i] >= 65 && password[i] <= 90) {
            count_uppercase++;
        } else if (password[i] >= 97 && password[i] <= 122) {
            count_lowercase++;
        } else if (password[i] >= 33 && password[i] <= 47 || password[i] >= 58 && password[i] <= 64 || password[i] >= 91 && password[i] <= 96 || password[i] >= 123 && password[i] <= 126) {
            count_special_chars++;
        }
    }

    if (length < 8) {
        printf("Password is too short.\n");
        return;
    }

    if (count_numbers < 2) {
        printf("Password must contain at least two numbers.\n");
        return;
    }

    if (count_uppercase < 1) {
        printf("Password must contain at least one uppercase letter.\n");
        return;
    }

    if (count_lowercase < 1) {
        printf("Password must contain at least one lowercase letter.\n");
        return;
    }

    if (count_special_chars < 1) {
        printf("Password must contain at least one special character.\n");
        return;
    }

    printf("Password is strong.\n");
}

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    if (strlen(password) >= 8) {
        is_strong_password(password);
    } else {
        printf("Password is too short.\n");
    }
    return 0;
}