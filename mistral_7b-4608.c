//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 12

int main() {
    char password[LENGTH + 1];
    int i, randomIndex1, randomIndex2;

    srand(time(NULL));

    printf("Generating a secure password of length %d...\n", LENGTH);

    for (i = 0; i < LENGTH; i++) {
        randomIndex1 = rand() % 3; // 0: lowercase, 1: uppercase, 2: digits
        randomIndex2 = rand() % 3;

        switch (randomIndex1) {
            case 0:
                password[i] = 'a' + rand() % 26;
                break;
            case 1:
                password[i] = 'A' + rand() % 26;
                break;
            case 2:
                password[i] = '0' + rand() % 10;
                break;
        }

        switch (randomIndex2) {
            case 0:
                password[i] = (password[i] < 'a' || password[i] > 'z') ? password[i] : password[i] + rand() % 13 - 10;
                break;
            case 1:
                password[i] = (password[i] < 'A' || password[i] > 'Z') ? password[i] : password[i] + rand() % 13 - 8;
                break;
            case 2:
                password[i] = (password[i] < '0' || password[i] > '9') ? password[i] : password[i] + rand() % 5 - 2;
                break;
        }
    }

    password[LENGTH] = '\0';

    printf("Your secure password is: %s\n", password);

    return 0;
}