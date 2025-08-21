//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: romantic
#include <stdio.h>
#include <openssl/evp.h>

#define BUFSIZE 1024

int main(int argc, char **argv)
{
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <key> <input> <output>\n", argv[0]);
        return -1;
    }

    // Load the key
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_CipherInit(ctx, EVP_aes_256_cfb(), NULL, (unsigned char *)argv[1], 16);

    // Read the input file
    FILE *input = fopen(argv[2], "rb");
    if (input == NULL) {
        perror("Error opening input file");
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    // Create the output file
    FILE *output = fopen(argv[3], "wb");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(input);
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    // Encrypt the input file
    unsigned char buf[BUFSIZE];
    int len;
    while ((len = fread(buf, 1, BUFSIZE, input)) > 0) {
        EVP_CipherUpdate(ctx, buf, &len, buf, len);
        fwrite(buf, 1, len, output);
    }

    // Finish the encryption
    EVP_CipherFinal(ctx, buf, &len);
    fwrite(buf, 1, len, output);

    // Close the files and free the context
    fclose(input);
    fclose(output);
    EVP_CIPHER_CTX_free(ctx);

    return 0;
}