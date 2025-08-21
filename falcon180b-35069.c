//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 16

int main() {
    char password[PASSWORD_LENGTH];
    srand(time(NULL));

    // Add uppercase letters
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (rand() % 2 == 0) {
            password[i] = 'A' + rand() % 26;
        } else {
            password[i] = 'a' + rand() % 26;
        }
    }

    // Add lowercase letters
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (rand() % 2 == 0) {
            password[i] = 'a' + rand() % 26;
        } else {
            password[i] = 'A' + rand() % 26;
        }
    }

    // Add numbers
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = '0' + rand() % 10;
    }

    // Add special characters
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (rand() % 2 == 0) {
            password[i] = "!@#$%^&*()_+";
        } else {
            password[i] = "{}[]-=_+";
        }
    }

    // Shuffle the characters
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    printf("Your secure password is: %s\n", password);

    return 0;
}