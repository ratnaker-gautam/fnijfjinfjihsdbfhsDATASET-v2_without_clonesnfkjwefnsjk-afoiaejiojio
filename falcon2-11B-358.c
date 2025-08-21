//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void encrypt(char* str, int key) {
    int i, j;
    char cipher[MAX_LEN];

    for (i = 0; i < strlen(str); i++) {
        cipher[i] = str[i];

        if (islower(str[i])) {
            j = (str[i] - 'a' + key) % 26;
            cipher[i] = (j + 'a');
        } else {
            j = (str[i] - 'A' + key) % 26;
            cipher[i] = (j + 'A');
        }
    }

    printf("%s\n", cipher);
}

void decrypt(char* str, int key) {
    int i, j;
    char plain[MAX_LEN];

    for (i = 0; i < strlen(str); i++) {
        plain[i] = str[i];

        if (islower(str[i])) {
            j = (str[i] - 'a' + key) % 26;
            plain[i] = (j + 'a');
        } else {
            j = (str[i] - 'A' + key) % 26;
            plain[i] = (j + 'A');
        }
    }

    printf("%s\n", plain);
}

int main() {
    char str[MAX_LEN];
    int key = 1;

    printf("Enter a message: ");
    fgets(str, MAX_LEN, stdin);

    encrypt(str, key);
    printf("Encrypted: %s\n", str);

    decrypt(str, key);
    printf("Decrypted: %s\n", str);

    return 0;
}