//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define KEY_LENGTH 16

void generate_key(char *key, int length) {
    // Generate a random key for encryption
    const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int characters_length = strlen(characters);
    
    for (int i = 0; i < length; i++) {
        key[i] = characters[rand() % characters_length];
    }
    key[length] = '\0';  // Null-terminate the key
}

void encrypt(const char *input_file, const char *output_file, const char *key) {
    FILE *input = fopen(input_file, "rb");
    FILE *output = fopen(output_file, "wb");
    
    if (!input || !output) {
        fprintf(stderr, "Error opening files.\n");
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t bytes_read;
    size_t key_length = strlen(key);
    
    while ((bytes_read = fread(buffer, sizeof(unsigned char), BUFFER_SIZE, input)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            buffer[i] ^= key[i % key_length];  // Simple XOR encryption
        }
        fwrite(buffer, sizeof(unsigned char), bytes_read, output);
    }

    fclose(input);
    fclose(output);
}

void decrypt(const char *input_file, const char *output_file, const char *key) {
    encrypt(input_file, output_file, key);  // Decrypting is the same as encrypting with XOR
}

int main(int argc, char *argv[]) {
    // Seed the random number generator
    srand(time(NULL));

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <encrypt/decrypt> <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *operation = argv[1];
    const char *input_file = argv[2];
    const char *output_file = argv[3];

    char key[KEY_LENGTH + 1];
    generate_key(key, KEY_LENGTH);  // Generate the encryption key

    if (strcmp(operation, "encrypt") == 0) {
        encrypt(input_file, output_file, key);
        printf("Encryption complete. Key used: %s\n", key);
    } else if (strcmp(operation, "decrypt") == 0) {
        // Instruct the user to provide the key for decryption
        printf("Enter the key for decryption: ");
        char input_key[KEY_LENGTH + 1];
        scanf("%s", input_key);

        if (strcmp(input_key, key) != 0) {
            fprintf(stderr, "Invalid key! Decryption failed.\n");
            return EXIT_FAILURE;
        }
        
        decrypt(input_file, output_file, input_key);
        printf("Decryption complete.\n");
    } else {
        fprintf(stderr, "Invalid operation. Use 'encrypt' or 'decrypt'.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}