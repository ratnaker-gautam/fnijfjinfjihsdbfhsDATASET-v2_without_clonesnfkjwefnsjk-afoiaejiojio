//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/md5.h>

#define BUFFER_SIZE 4096

// Function to read file into buffer
void read_file(const char *filename, unsigned char *buffer) {
    int file_descriptor;
    struct stat file_stat;

    // Open the file
    if ((file_descriptor = open(filename, O_RDONLY)) == -1) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    // Get the file size
    if (fstat(file_descriptor, &file_stat) == -1) {
        printf("Error getting file size\n");
        exit(1);
    }

    // Read the file into the buffer
    if (read(file_descriptor, buffer, file_stat.st_size)!= file_stat.st_size) {
        printf("Error reading file\n");
        exit(1);
    }

    // Close the file
    if (close(file_descriptor) == -1) {
        printf("Error closing file\n");
        exit(1);
    }
}

// Function to generate MD5 hash of a buffer
void md5_hash(const unsigned char *buffer, unsigned char *hash) {
    MD5_CTX md5_context;
    MD5_Init(&md5_context);
    MD5_Update(&md5_context, buffer, strlen((char *)buffer));
    MD5_Final(hash, &md5_context);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    unsigned char buffer[BUFFER_SIZE];
    unsigned char hash[MD5_DIGEST_LENGTH];
    char hex_hash[MD5_DIGEST_LENGTH * 2 + 1];

    read_file(argv[1], buffer);
    md5_hash(buffer, hash);

    // Convert hash to hexadecimal string
    for (int i = 0; i < MD5_DIGEST_LENGTH; i++) {
        sprintf(&hex_hash[i * 2], "%02x", hash[i]);
    }
    hex_hash[MD5_DIGEST_LENGTH * 2] = '\0';

    printf("MD5 hash of %s is: %s\n", argv[1], hex_hash);

    return 0;
}