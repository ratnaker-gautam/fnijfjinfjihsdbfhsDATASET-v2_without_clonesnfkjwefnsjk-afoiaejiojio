//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Function declarations
void encrypt(char *input, char *output, const char *key);
void decrypt(char *input, char *output, const char *key);
void generate_key(const char *password, char *key, size_t key_size);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <encrypt/decrypt> <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *mode = argv[1];
    const char *input_file = argv[2];
    const char *output_file = argv[3];
    char key[32]; // Can use a specific size for keys (e.g., 256-bit keys)
    generate_key("my_secret_password", key, sizeof(key)); // Key generation with a password

    FILE *in_fp = fopen(input_file, "rb");
    FILE *out_fp = fopen(output_file, "wb");
    
    if (!in_fp || !out_fp) {
        perror("File opening failed");
        return EXIT_FAILURE;
    }

    if (strcmp(mode, "encrypt") == 0) {
        char buffer[1024];
        while (fread(buffer, sizeof(char), sizeof(buffer), in_fp) > 0) {
            char encrypted[1024];
            encrypt(buffer, encrypted, key);
            fwrite(encrypted, sizeof(char), sizeof(buffer), out_fp);
        }
    } else if (strcmp(mode, "decrypt") == 0) {
        char buffer[1024];
        while (fread(buffer, sizeof(char), sizeof(buffer), in_fp) > 0) {
            char decrypted[1024];
            decrypt(buffer, decrypted, key);
            fwrite(decrypted, sizeof(char), sizeof(buffer), out_fp);
        }
    } else {
        fprintf(stderr, "Invalid mode. Use 'encrypt' or 'decrypt'.\n");
        fclose(in_fp);
        fclose(out_fp);
        return EXIT_FAILURE;
    }

    fclose(in_fp);
    fclose(out_fp);
    return EXIT_SUCCESS;
}

// Simple XOR encryption function
void encrypt(char *input, char *output, const char *key) {
    size_t len = strlen(input);
    for (size_t i = 0; i < len; i++) {
        output[i] = input[i] ^ key[i % strlen(key)];
    }
    output[len] = '\0'; // Null-terminate the output string
}

// Simple XOR decryption function
void decrypt(char *input, char *output, const char *key) {
    size_t len = strlen(input);
    for (size_t i = 0; i < len; i++) {
        output[i] = input[i] ^ key[i % strlen(key)];
    }
    output[len] = '\0'; // Null-terminate the output string
}

// Generate a key based on a password using a simple hashing technique
void generate_key(const char *password, char *key, size_t key_size) {
    size_t password_len = strlen(password);
    for (size_t i = 0; i < key_size - 1; i++) {
        key[i] = password[i % password_len];
    }
    key[key_size - 1] = '\0'; // Ensure the key is null-terminated
}