//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

#define KEY_SIZE 32
#define IV_SIZE 16

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the input file
    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        fprintf(stderr, "Error: could not open input file '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }
    fseek(input_file, 0, SEEK_END);
    long input_file_size = ftell(input_file);
    rewind(input_file);
    char *input_buffer = malloc(input_file_size);
    if (input_buffer == NULL) {
        fprintf(stderr, "Error: could not allocate memory for input buffer\n");
        fclose(input_file);
        return EXIT_FAILURE;
    }
    fread(input_buffer, 1, input_file_size, input_file);
    fclose(input_file);

    // Generate a random key and IV
    unsigned char key[KEY_SIZE];
    unsigned char iv[IV_SIZE];
    if (RAND_bytes(key, KEY_SIZE) != 1) {
        fprintf(stderr, "Error: could not generate random key\n");
        free(input_buffer);
        return EXIT_FAILURE;
    }
    if (RAND_bytes(iv, IV_SIZE) != 1) {
        fprintf(stderr, "Error: could not generate random IV\n");
        free(input_buffer);
        return EXIT_FAILURE;
    }

    // Create a new cipher context
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        fprintf(stderr, "Error: could not create cipher context\n");
        free(input_buffer);
        return EXIT_FAILURE;
    }

    // Initialize the cipher context for encryption
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv) != 1) {
        fprintf(stderr, "Error: could not initialize cipher context for encryption\n");
        EVP_CIPHER_CTX_free(ctx);
        free(input_buffer);
        return EXIT_FAILURE;
    }

    // Encrypt the input buffer
    int output_buffer_size = input_file_size + EVP_CIPHER_CTX_block_size(ctx);
    char *output_buffer = malloc(output_buffer_size);
    if (output_buffer == NULL) {
        fprintf(stderr, "Error: could not allocate memory for output buffer\n");
        EVP_CIPHER_CTX_free(ctx);
        free(input_buffer);
        return EXIT_FAILURE;
    }
    int output_buffer_length;
    if (EVP_EncryptUpdate(ctx, output_buffer, &output_buffer_length, input_buffer, input_file_size) != 1) {
        fprintf(stderr, "Error: could not encrypt input buffer\n");
        EVP_CIPHER_CTX_free(ctx);
        free(input_buffer);
        free(output_buffer);
        return EXIT_FAILURE;
    }
    if (EVP_EncryptFinal_ex(ctx, output_buffer + output_buffer_length, &output_buffer_length) != 1) {
        fprintf(stderr, "Error: could not finalize encryption\n");
        EVP_CIPHER_CTX_free(ctx);
        free(input_buffer);
        free(output_buffer);
        return EXIT_FAILURE;
    }

    // Write the encrypted output buffer to the output file
    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        fprintf(stderr, "Error: could not open output file '%s'\n", argv[2]);
        EVP_CIPHER_CTX_free(ctx);
        free(input_buffer);
        free(output_buffer);
        return EXIT_FAILURE;
    }
    fwrite(output_buffer, 1, output_buffer_length, output_file);
    fclose(output_file);

    // Clean up
    EVP_CIPHER_CTX_free(ctx);
    free(input_buffer);
    free(output_buffer);

    return EXIT_SUCCESS;
}