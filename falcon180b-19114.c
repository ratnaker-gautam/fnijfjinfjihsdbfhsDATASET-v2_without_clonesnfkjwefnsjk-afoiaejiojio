//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000000

void encrypt(char* original, char* encrypted);
void decrypt(char* encrypted, char* decrypted);

int main() {
    char original[MAX_SIZE];
    char encrypted[MAX_SIZE];
    char decrypted[MAX_SIZE];

    printf("Enter the original message: ");
    fgets(original, MAX_SIZE, stdin);

    encrypt(original, encrypted);

    printf("Encrypted message: %s\n", encrypted);

    decrypt(encrypted, decrypted);

    printf("Decrypted message: %s\n", decrypted);

    return 0;
}

void encrypt(char* original, char* encrypted) {
    int i = 0, j = 0;

    while (original[i]!= '\0') {
        encrypted[j] = original[i] + 13;
        i++;
        j++;
    }

    encrypted[j] = '\0';
}

void decrypt(char* encrypted, char* decrypted) {
    int i = 0, j = 0;

    while (encrypted[i]!= '\0') {
        decrypted[j] = encrypted[i] - 13;
        i++;
        j++;
    }

    decrypted[j] = '\0';
}