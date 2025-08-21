//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Function to generate a random password */
void generatePassword(char *password, int length) {
    const char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < length; i++) {
        password[i] = chars[rand() % (sizeof(chars) - 1)];
    }
    password[length] = '\0';
}

/* Function to check if a password is strong enough */
int isStrongPassword(char *password) {
    int hasUpper = 0;
    int hasLower = 0;
    int hasNumber = 0;
    int hasSpecial = 0;
    int length = strlen(password);
    for (int i = 0; i < length; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            hasUpper = 1;
        } else if (password[i] >= 'a' && password[i] <= 'z') {
            hasLower = 1;
        } else if (password[i] >= '0' && password[i] <= '9') {
            hasNumber = 1;
        } else {
            hasSpecial = 1;
        }
    }
    if (length >= 8 && hasUpper && hasLower && hasNumber && hasSpecial) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int length = 12;
    char password[length + 1];
    srand(time(NULL));
    generatePassword(password, length);
    printf("Generated password: %s\n", password);
    if (isStrongPassword(password)) {
        printf("Password is strong enough.\n");
    } else {
        printf("Password is not strong enough.\n");
    }
    return 0;
}