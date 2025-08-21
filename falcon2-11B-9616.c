//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt the string using XOR operation
void encrypt(char* str) {
    int len = strlen(str);
    char cipher[len + 1];
    int i, j;

    for (i = 0; i < len; i++) {
        cipher[i] = (str[i] + str[i + 1]) % 26;
        if (cipher[i] < 'a')
            cipher[i] += 'a' - 'A';
        else if (cipher[i] < 'z')
            cipher[i] -= 'a' - 'A';
        else
            cipher[i] -= 'z' - 'a';
    }
    cipher[i] = '\0';

    printf("Encrypted string: %s\n", cipher);
}

// Function to decrypt the string using XOR operation
void decrypt(char* str) {
    int len = strlen(str);
    char plain[len + 1];
    int i, j;

    for (i = 0; i < len; i++) {
        plain[i] = (str[i] + str[i + 1]) % 26;
        if (plain[i] < 'a')
            plain[i] += 'a' - 'A';
        else if (plain[i] < 'z')
            plain[i] -= 'a' - 'A';
        else
            plain[i] -= 'z' - 'a';
    }
    plain[i] = '\0';

    printf("Decrypted string: %s\n", plain);
}

int main() {
    char str[100];
    printf("Enter a string to encrypt: ");
    fgets(str, 100, stdin);

    encrypt(str);
    decrypt(str);

    return 0;
}