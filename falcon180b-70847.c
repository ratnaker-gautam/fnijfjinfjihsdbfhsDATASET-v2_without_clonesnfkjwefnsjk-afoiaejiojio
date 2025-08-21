//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 20
#define MIN_PASSWORD_LENGTH 8
#define CHARACTER_SET_SIZE 62
#define CHARACTER_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"

// Function to generate a random password
char* generatePassword(int length) {
    char* password = (char*)malloc(length + 1);
    if (password == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        password[i] = CHARACTER_SET[rand() % CHARACTER_SET_SIZE];
    }
    password[length] = '\0';
    return password;
}

// Recursive function to generate a password with a minimum length of minLength and a maximum length of maxLength
char* generatePasswordRecursive(int minLength, int maxLength) {
    int length = rand() % (maxLength - minLength + 1) + minLength;
    char* password = generatePassword(length);
    if (length == minLength) {
        return password;
    } else {
        char* newPassword = generatePasswordRecursive(minLength, maxLength);
        int newLength = strlen(newPassword);
        int diff = newLength - length;
        password = (char*)realloc(password, newLength + 1);
        strcat(password, newPassword);
        return password;
    }
}

// Main function
int main() {
    int minLength = MIN_PASSWORD_LENGTH;
    int maxLength = MAX_PASSWORD_LENGTH;
    char* password = generatePasswordRecursive(minLength, maxLength);
    printf("Your secure password is: %s\n", password);
    free(password);
    return 0;
}