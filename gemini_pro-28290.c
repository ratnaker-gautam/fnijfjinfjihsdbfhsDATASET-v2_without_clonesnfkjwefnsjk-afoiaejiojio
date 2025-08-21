//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Function to calculate the SHA256 hash of a string
unsigned char *sha256(const unsigned char *str, size_t len) {
  unsigned char *hash = (unsigned char *)malloc(SHA256_DIGEST_LENGTH);
  if (hash == NULL) {
    perror("malloc");
    return NULL;
  }

  SHA256_CTX ctx;
  SHA256_Init(&ctx);
  SHA256_Update(&ctx, str, len);
  SHA256_Final(hash, &ctx);

  return hash;
}

// Function to print a byte array as a hexadecimal string
void print_hex(const unsigned char *buf, size_t len) {
  for (size_t i = 0; i < len; i++) {
    printf("%02x", buf[i]);
  }
  printf("\n");
}

int main() {
  // Get the input string from the user
  char *str = (char *)malloc(1024);
  if (str == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }

  printf("Enter a string to hash: ");
  fgets(str, 1024, stdin);

  // Calculate the SHA256 hash of the input string
  unsigned char *hash = sha256((const unsigned char *)str, strlen(str));
  if (hash == NULL) {
    perror("sha256");
    free(str);
    return EXIT_FAILURE;
  }

  // Print the SHA256 hash as a hexadecimal string
  printf("SHA256 hash: ");
  print_hex(hash, SHA256_DIGEST_LENGTH);

  // Free the allocated memory
  free(str);
  free(hash);

  return EXIT_SUCCESS;
}