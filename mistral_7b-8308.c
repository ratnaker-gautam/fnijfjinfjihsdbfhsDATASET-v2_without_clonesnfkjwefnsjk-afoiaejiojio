//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char key[26];
    int shift;
} EncryptKey;

void generate_key(EncryptKey* key) {
    int i;
    for (i = 0; i < 26; i++) {
        key->key[i] = 'A' + i;
    }
    key->shift = 3;
}

void print_menu() {
    printf("1. Encrypt\n");
    printf("2. Decrypt\n");
    printf("3. Exit\n");
}

void encrypt(char* plaintext, EncryptKey key) {
    int i;
    for (i = 0; plaintext[i] != '\0'; i++) {
        if (plaintext[i] >= 'A' && plaintext[i] <= 'Z') {
            plaintext[i] = ((plaintext[i] - 'A' + key.shift) % 26) + 'A';
        }
    }
}

void decrypt(char* ciphertext, EncryptKey key) {
    int i;
    for (i = 0; ciphertext[i] != '\0'; i++) {
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            ciphertext[i] = ((ciphertext[i] - 'A' - key.shift + 26) % 26) + 'A';
        }
    }
}

int main() {
    EncryptKey key;
    generate_key(&key);
    char plaintext[100], ciphertext[100];
    int choice, i;

    while (1) {
        print_menu();
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter plaintext: ");
            fgets(plaintext, sizeof(plaintext), stdin);
            plaintext[strcspn(plaintext, "\n")] = '\0';
            encrypt(plaintext, key);
            printf("Encrypted text: %s\n", plaintext);
        } else if (choice == 2) {
            printf("Enter ciphertext: ");
            fgets(ciphertext, sizeof(ciphertext), stdin);
            ciphertext[strcspn(ciphertext, "\n")] = '\0';
            decrypt(ciphertext, key);
            printf("Decrypted text: %s\n", ciphertext);
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}