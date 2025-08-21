//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <openssl/sha.h>

#define BUFFER_SIZE 1024
#define CHECK_INTERVAL 5

void calculate_file_hash(const char *filename, unsigned char *hash_output) {
    SHA_CTX sha_ctx;
    unsigned char buffer[BUFFER_SIZE];
    size_t bytes_read;

    SHA1_Init(&sha_ctx);
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        SHA1_Update(&sha_ctx, buffer, bytes_read);
    }

    SHA1_Final(hash_output, &sha_ctx);
    fclose(file);
}

void print_hash(unsigned char *hash) {
    for (int i = 0; i < SHA_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int compare_hashes(unsigned char *hash1, unsigned char *hash2) {
    return memcmp(hash1, hash2, SHA_DIGEST_LENGTH);
}

int main() {
    const char *filename = "monitored_file.txt"; // Change this to the file you want to monitor
    unsigned char last_hash[SHA_DIGEST_LENGTH];

    // Calculate the initial hash of the file
    calculate_file_hash(filename, last_hash);
    printf("Initial hash of '%s': ", filename);
    print_hash(last_hash);

    while (1) {
        sleep(CHECK_INTERVAL);
        
        unsigned char current_hash[SHA_DIGEST_LENGTH];
        calculate_file_hash(filename, current_hash);
        printf("Current hash of '%s': ", filename);
        print_hash(current_hash);

        // Compare current hash with the last hash
        if (compare_hashes(last_hash, current_hash) != 0) {
            printf("ALERT: File '%s' has been modified!\n", filename);
            memcpy(last_hash, current_hash, SHA_DIGEST_LENGTH); // Update the last hash
        } else {
            printf("No changes detected in '%s'.\n", filename);
        }
    }

    return 0; // This will never be reached under normal operation
}