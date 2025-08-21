//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

#define BUFFER_SIZE 1024

void hash_sha256(const char* input, unsigned char output[SHA256_DIGEST_LENGTH]) {
    SHA256((unsigned char*)input, strlen(input), output);
}

void print_hash(unsigned char hash[SHA256_DIGEST_LENGTH]) {
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

void read_file_content(const char* filename, char* buffer, size_t buf_size) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        perror("File open error");
        exit(EXIT_FAILURE);
    }
    size_t bytes_read = fread(buffer, 1, buf_size, file);
    buffer[bytes_read] = '\0'; // Null-terminate the string
    fclose(file);
}

void hash_file(const char* filename) {
    char buffer[BUFFER_SIZE];
    unsigned char hash[SHA256_DIGEST_LENGTH];

    read_file_content(filename, buffer, BUFFER_SIZE);
    hash_sha256(buffer, hash);
    printf("SHA-256 hash of %s: ", filename);
    print_hash(hash);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file1> [file2] ... [fileN]\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        hash_file(argv[i]);
    }

    return EXIT_SUCCESS;
}