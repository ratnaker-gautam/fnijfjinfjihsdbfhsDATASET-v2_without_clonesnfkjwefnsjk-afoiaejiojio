//MISTRAL-7B DATASET v1.0 Category: Cryptographic hash function ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/sha.h>

// Creature from the Abyss, known as HashGob
typedef struct HashGob {
    unsigned char hash[SHA256_DIGEST_LENGTH];
} HashGob;

// Function to read file content into a HashGob
int devourFile(const char *filename, HashGob *hashGob) {
    int fd;
    char buffer[1024];
    size_t bytesRead;

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    SHA256_CTX ctx;
    SHA256_Init(&ctx);

    while ((bytesRead = read(fd, buffer, sizeof(buffer))) > 0) {
        SHA256_Update(&ctx, buffer, bytesRead);
    }

    close(fd);

    SHA256_Final(hashGob->hash, &ctx);
    return 0;
}

// Function to print the HashGob's hash
void printHash(HashGob hashGob) {
    int i;

    printf("Hash: ");
    for (i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hashGob.hash[i]);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    HashGob hashGob;

    if (devourFile(argv[1], &hashGob)) {
        return 1;
    }

    printHash(hashGob);
    return 0;
}