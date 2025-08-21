//Falcon2-11B DATASET v1.0 Category: Secure Password Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

// Function to generate a random string of characters
char* generateRandomString(int length) {
    char* randomString = (char*)malloc(length + 1);
    if (randomString == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    int i;
    for (i = 0; i < length; i++) {
        randomString[i] = 'A' + rand() % 26;
    }
    randomString[length] = '\0';
    return randomString;
}

// Function to generate a secure password
char* generateSecurePassword(int length) {
    char* randomString = generateRandomString(length);
    if (randomString == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    char* securePassword = (char*)malloc(length + 1);
    if (securePassword == NULL) {
        free(randomString);
        printf("Memory allocation failed\n");
        return NULL;
    }
    int i;
    for (i = 0; i < length; i++) {
        if (isalpha(randomString[i])) {
            securePassword[i] = randomString[i];
        } else if (isdigit(randomString[i])) {
            securePassword[i] = '0' + randomString[i] - '0';
        } else {
            securePassword[i] = '_';
        }
    }
    securePassword[length] = '\0';
    free(randomString);
    return securePassword;
}

int main() {
    int length = 10;
    char* securePassword = generateSecurePassword(length);
    if (securePassword!= NULL) {
        printf("Secure password: %s\n", securePassword);
        free(securePassword);
    }
    return 0;
}