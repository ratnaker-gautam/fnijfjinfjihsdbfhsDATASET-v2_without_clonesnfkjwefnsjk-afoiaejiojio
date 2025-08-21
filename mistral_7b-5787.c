//MISTRAL-7B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define KEY_SIZE 256

typedef struct {
    unsigned char data[KEY_SIZE];
} SunnyPrivateKey, SunnyPublicKey;

void sunny_randomize(unsigned char* data, int size) {
    int i;
    for (i = 0; i < size; ++i) {
        data[i] = (unsigned char) (rand() % 256);
    }
}

void sunny_generate_private_key(SunnyPrivateKey* private_key) {
    printf("Generating private key...\n");
    sunny_randomize(private_key->data, KEY_SIZE);
}

void sunny_generate_public_key(SunnyPrivateKey private_key, SunnyPublicKey* public_key) {
    int i;
    printf("Generating public key...\n");
    for (i = 0; i < KEY_SIZE; ++i) {
        public_key->data[i] = private_key.data[i] + i;
    }
}

void sunny_encrypt(SunnyPublicKey public_key, unsigned char* message, int message_size) {
    int i;
    printf("Encrypting message...\n");
    for (i = 0; i < message_size; ++i) {
        message[i] ^= public_key.data[i % KEY_SIZE];
    }
}

void sunny_decrypt(SunnyPrivateKey private_key, unsigned char* encrypted_message, int message_size) {
    int i;
    printf("Decrypting message...\n");
    for (i = 0; i < message_size; ++i) {
        encrypted_message[i] ^= private_key.data[i % KEY_SIZE];
    }
}

int main() {
    SunnyPrivateKey my_private_key;
    SunnyPublicKey my_public_key;
    unsigned char message[] = "Hello, Sunny Key Algorithm!";
    unsigned char encrypted_message[KEY_SIZE];

    srand(time(NULL));

    sunny_generate_private_key(&my_private_key);
    sunny_generate_public_key(my_private_key, &my_public_key);

    printf("My Private Key:");
    for (int i = 0; i < KEY_SIZE; ++i) {
        printf(" %02X", my_private_key.data[i]);
    }
    printf("\n");

    printf("My Public Key:");
    for (int i = 0; i < KEY_SIZE; ++i) {
        printf(" %02X", my_public_key.data[i]);
    }
    printf("\n");

    sunny_encrypt(my_public_key, message, sizeof(message));

    printf("Encrypted Message:");
    for (int i = 0; i < sizeof(message); ++i) {
        printf(" %02X", encrypted_message[i]);
    }
    printf("\n");

    sunny_decrypt(my_private_key, encrypted_message, sizeof(message));

    printf("Decrypted Message: %s\n", message);

    return 0;
}