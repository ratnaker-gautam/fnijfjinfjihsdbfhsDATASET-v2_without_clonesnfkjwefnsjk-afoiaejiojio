//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 1024
#define MAX_DATA_SIZE 1024

typedef struct {
    int n;
    int e;
} PublicKey;

typedef struct {
    int n;
    int d;
} PrivateKey;

int generate_keys(PublicKey *public_key, PrivateKey *private_key) {
    int p = 2, q = 3;
    int n = p * q;
    int phi_n = (p - 1) * (q - 1);
    int e = 65537;

    // Calculate d such that d * e = 1 mod phi_n
    int d = 0;
    for (int i = 1; i < phi_n; i++) {
        if ((e * i) % phi_n == 1) {
            d = i;
            break;
        }
    }

    public_key->n = n;
    public_key->e = e;
    private_key->n = n;
    private_key->d = d;

    return 0;
}

int encrypt(int data, PublicKey *public_key) {
    int result = 0;
    result = (data * public_key->e) % public_key->n;
    return result;
}

int decrypt(int encrypted_data, PrivateKey *private_key) {
    int result = 0;
    result = (encrypted_data * private_key->d) % private_key->n;
    return result;
}

int main() {
    PublicKey public_key;
    PrivateKey private_key;
    char message[MAX_DATA_SIZE] = "Hello, World!";
    int message_size = strlen(message);

    generate_keys(&public_key, &private_key);

    for (int i = 0; i < message_size; i++) {
        int char_code = message[i];
        int encrypted_data = encrypt(char_code, &public_key);
        int decrypted_data = decrypt(encrypted_data, &private_key);

        printf("%c", decrypted_data);
    }

    return 0;
}