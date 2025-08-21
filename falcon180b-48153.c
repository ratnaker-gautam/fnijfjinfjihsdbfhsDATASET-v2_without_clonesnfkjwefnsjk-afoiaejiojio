//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

// Function to generate a random password
void generatePassword(char password[], int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
    int i;
    for (i = 0; i < length; i++) {
        int randomIndex = rand() % strlen(charset);
        password[i] = charset[randomIndex];
    }
    password[length] = '\0';
}

// Function to check if the generated password meets the criteria
int checkPassword(char password[]) {
    int length = strlen(password);
    int hasUppercase = 0, hasLowercase = 0, hasNumber = 0, hasSpecialChar = 0;
    int i;
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUppercase = 1;
        } else if (islower(password[i])) {
            hasLowercase = 1;
        } else if (isdigit(password[i])) {
            hasNumber = 1;
        } else if (strchr(",!@#$%^&*()_+~`|}{[]\:;?><,./-=", password[i])!= NULL) {
            hasSpecialChar = 1;
        }
    }
    return (hasUppercase && hasLowercase && hasNumber && hasSpecialChar);
}

int main() {
    char password[100];
    int length = 12;
    int i;
    for (i = 0; i < 100; i++) {
        generatePassword(password, length);
        if (checkPassword(password)) {
            printf("Generated password: %s\n", password);
            return 0;
        }
    }
    printf("Failed to generate a secure password.\n");
    return 1;
}