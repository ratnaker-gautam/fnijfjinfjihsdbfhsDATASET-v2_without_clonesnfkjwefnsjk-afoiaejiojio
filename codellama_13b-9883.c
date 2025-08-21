//Code Llama-13B DATASET v1.0 Category: Cryptographic hash function ; Style: cheerful
// Cryptographic Hash Function Example Program
// In a cheerful style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <openssl/sha.h>

#define BLOCK_SIZE 1024
#define HASH_SIZE 32

// Structure to hold the hash result
typedef struct {
  uint8_t hash[HASH_SIZE];
} hash_result_t;

// Function to calculate the hash of a file
void calculate_hash(const char *file_path, hash_result_t *result) {
  FILE *file = fopen(file_path, "rb");
  if (!file) {
    fprintf(stderr, "Error: Could not open file %s\n", file_path);
    exit(1);
  }

  // Initialize the hash context
  SHA256_CTX ctx;
  SHA256_Init(&ctx);

  // Read the file in blocks
  uint8_t buffer[BLOCK_SIZE];
  size_t bytes_read;
  while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, file)) > 0) {
    // Update the hash with the block
    SHA256_Update(&ctx, buffer, bytes_read);
  }

  // Finalize the hash
  SHA256_Final(result->hash, &ctx);

  fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
  // Check the number of arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <file_path>\n", argv[0]);
    exit(1);
  }

  // Get the file path
  const char *file_path = argv[1];

  // Calculate the hash of the file
  hash_result_t result;
  calculate_hash(file_path, &result);

  // Print the hash
  printf("Hash of %s: ", file_path);
  for (int i = 0; i < HASH_SIZE; i++) {
    printf("%02x", result.hash[i]);
  }
  printf("\n");

  return 0;
}