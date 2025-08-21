//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 16
#define CHAR_SET_SIZE 94

// Function to generate a random password
void generate_password(char* password, int length) {
    const char* char_set = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>?/";
    int char_set_size = strlen(char_set);
    for (int i = 0; i < length; i++) {
        password[i] = char_set[rand() % char_set_size];
    }
    password[length] = '\0';
}

// Function to validate the generated password
int validate_password(char* password) {
    int lowercase = 0;
    int uppercase = 0;
    int digit = 0;
    int special = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isalpha(password[i]) && islower(password[i])) {
            lowercase = 1;
        } else if (isalpha(password[i]) && isupper(password[i])) {
            uppercase = 1;
        } else if (isdigit(password[i])) {
            digit = 1;
        } else {
            special = 1;
        }
    }
    if (lowercase && uppercase && digit && special) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));
    char password[MAX_PASSWORD_LENGTH];
    int length = rand() % MAX_PASSWORD_LENGTH + 8;
    generate_password(password, length);
    printf("Enter the password to access thy love's heart:\n");
    scanf("%s", password);
    if (validate_password(password)) {
        printf("Thou art granted access, my sweet.\n");
    } else {
        printf("Alas, thy password is not strong enough.\n");
    }
    return 0;
}