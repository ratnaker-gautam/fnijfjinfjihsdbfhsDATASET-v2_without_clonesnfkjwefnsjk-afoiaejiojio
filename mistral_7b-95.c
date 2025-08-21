//MISTRAL-7B DATASET v1.0 Category: Modern Encryption ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <time.h>

#define KEY_SIZE 16
#define IV_SIZE 16
#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Generate random key and IV
    unsigned char key[KEY_SIZE], iv[IV_SIZE];
    RAND_bytes(key, KEY_SIZE);
    RAND_bytes(iv, IV_SIZE);

    // Open input and output files
    int input_fd = open(argv[1], O_RDONLY);
    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);

    if (input_fd < 0 || output_fd < 0) {
        perror("Error opening file");
        return 1;
    }

    // Initialize AES context
    AES_KEY aes_key;
    AES_set_encrypt_key(key, KEY_SIZE * 8, &aes_key);

    // Encryption loop
    ssize_t read_len, write_len;
    char buffer[BUFFER_SIZE];

    while ((read_len = read(input_fd, buffer, BUFFER_SIZE)) > 0) {
        // Pad input data if necessary
        size_t padding_len = AES_BLOCK_SIZE - (read_len % AES_BLOCK_SIZE);
        char padding[padding_len];
        memset(padding, padding_len, padding_len);
        read_len += padding_len;

        // Encrypt data
        size_t data_len = read_len;
        unsigned char *data = malloc(read_len);
        memcpy(data, buffer, read_len);
        AES_cbc_encrypt(data, data, data_len, &aes_key, iv, AES_ENCRYPT);

        // Write encrypted data to output file
        write_len = write(output_fd, data, data_len);
        if (write_len != data_len) {
            perror("Error writing to file");
            free(data);
            close(input_fd);
            close(output_fd);
            return 1;
        }

        free(data);
    }

    // Write remaining IV to output file
    write(output_fd, iv, IV_SIZE);

    close(input_fd);
    close(output_fd);

    printf("Encryption complete.\n");

    // Free memory and clean up
    free(key);
    free(iv);

    return 0;
}