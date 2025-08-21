//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 16

int main(int argc, char *argv[]) {
    if (argc != 1) {
        printf("Usage: %s\n", argv[0]);
        exit(1);
    }

    srand(time(NULL));

    char password[LENGTH + 1];
    int indexes[LENGTH];
    char types[LENGTH];

    for (int i = 0; i < LENGTH; ++i) {
        indexes[i] = i;
        types[i] = 'L'; // Lowercase letter
    }

    for (int i = 0; i < LENGTH / 2; ++i) {
        int j = rand() % (LENGTH - i) + i;
        swap(indexes[i], indexes[j]);
        swap(types[i], types[j]);
    }

    for (int i = 0; i < LENGTH; ++i) {
        int type = rand() % 3;
        switch (type) {
            case 0:
                password[i] = 'A' + rand() % 26;
                break;
            case 1:
                password[i] = 'A' + rand() % 26 + 32;
                break;
            case 2:
                password[i] = '0' + rand() % 10;
                break;
            case 3:
                password[i] = '!' + rand() % 32;
                break;
        }
    }

    password[LENGTH] = '\0';

    printf("Your secure password is: %s\n", password);

    return 0;
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}