//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 256
#define BUFFER_SIZE 1024
#define IV_SIZE 16

typedef struct {
    unsigned char iv[IV_SIZE];
    unsigned char key[KEY_SIZE];
} ShannonBox;

void generate_random_key(ShannonBox *shannonBox) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; ++i) {
        shannonBox->key[i] = (unsigned char)rand() % 256;
    }
}

void xor_encrypt(const unsigned char *plaintext, unsigned char *ciphertext, size_t length, const unsigned char *key) {
    for (size_t i = 0; i < length; ++i) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_SIZE];
    }
}

void write_to_file(const char *filename, const unsigned char *data, size_t length) {
    FILE *file = fopen(filename, "wb");
    if (file) {
        fwrite(data, length, 1, file);
        fclose(file);
    }
}

int main() {
    ShannonBox shannonBox;
    unsigned char plaintext[BUFFER_SIZE];
    unsigned char ciphertext[BUFFER_SIZE];
    unsigned char key[KEY_SIZE];
    unsigned char iv[IV_SIZE];
    FILE *inputFile = NULL;

    memset(shannonBox.key, 0, KEY_SIZE);
    memset(shannonBox.iv, 0, IV_SIZE);

    generate_random_key(&shannonBox);

    if ((inputFile = fopen("input.txt", "rb")) == NULL) {
        perror("Error opening input file.");
        return 1;
    }

    fread(plaintext, BUFFER_SIZE, 1, inputFile);
    fclose(inputFile);

    memcpy(shannonBox.iv, plaintext, IV_SIZE);

    xor_encrypt(plaintext, ciphertext, BUFFER_SIZE, shannonBox.key);

    write_to_file("output.bin", ciphertext, BUFFER_SIZE);

    printf("Encrypted data has been saved to output.bin\n");

    return 0;
}