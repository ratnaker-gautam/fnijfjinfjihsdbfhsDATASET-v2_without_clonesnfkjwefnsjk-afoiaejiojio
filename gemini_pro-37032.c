//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define ENCRYPT_KEY 0xDEADBEEF
#define DECRYPT_KEY 0xFEEDBEEF

uint32_t encrypt(uint32_t data) {
    data ^= ENCRYPT_KEY;
    data = (data << 16) | (data >> 16);
    data ^= DECRYPT_KEY;
    return data;
}

uint32_t decrypt(uint32_t data) {
    data ^= DECRYPT_KEY;
    data = (data << 16) | (data >> 16);
    data ^= ENCRYPT_KEY;
    return data;
}

int main() {
    char buffer[1024];
    uint32_t *data;
    int i;

    // Read the file into the buffer
    FILE *fp = fopen("file.txt", "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }
    fread(buffer, 1, sizeof(buffer), fp);
    fclose(fp);

    // Encrypt the buffer
    data = (uint32_t *)buffer;
    for (i = 0; i < sizeof(buffer) / sizeof(uint32_t); i++) {
        data[i] = encrypt(data[i]);
    }

    // Write the encrypted buffer to a new file
    fp = fopen("file.enc", "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }
    fwrite(buffer, 1, sizeof(buffer), fp);
    fclose(fp);

    // Decrypt the buffer
    for (i = 0; i < sizeof(buffer) / sizeof(uint32_t); i++) {
        data[i] = decrypt(data[i]);
    }

    // Write the decrypted buffer to a new file
    fp = fopen("file.dec", "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }
    fwrite(buffer, 1, sizeof(buffer), fp);
    fclose(fp);

    return EXIT_SUCCESS;
}