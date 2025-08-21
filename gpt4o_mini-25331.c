//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
#include <openssl/rand.h>

// Function to generate a random salt
void generate_salt(unsigned char *salt, size_t length) {
    if (RAND_bytes(salt, length) != 1) {
        fprintf(stderr, "Error generating salt\n");
        exit(EXIT_FAILURE);
    }
}

// Function to hash a password with SHA256 and include a salt
void hash_password(const char *password, unsigned char *salt, size_t salt_length, unsigned char *output_hash) {
    // Create a buffer for the salted password
    char salted_password[256];
    
    // Concatenate the password and the salt
    snprintf(salted_password, sizeof(salted_password), "%s", password);
    strncat(salted_password, (const char *)salt, salt_length);
    
    // Hash the salted password
    SHA256((unsigned char *)salted_password, strlen(salted_password), output_hash);
}

// Function to verify the password against a hashed version
int verify_password(const char *password, unsigned char *salt, size_t salt_length, unsigned char *expected_hash) {
    unsigned char computed_hash[SHA256_DIGEST_LENGTH];
    
    // Hash the password with the same salt
    hash_password(password, salt, salt_length, computed_hash);
    
    // Compare the computed hash with the expected hash
    return (memcmp(computed_hash, expected_hash, SHA256_DIGEST_LENGTH) == 0);
}

// Main function
int main() {
    const size_t salt_length = 16;
    unsigned char salt[salt_length];
    unsigned char password_hash[SHA256_DIGEST_LENGTH];
    char password[100];

    // Generate a random salt
    generate_salt(salt, salt_length);

    // Input the password from user
    printf("Enter a password to hash: ");
    if (fgets(password, sizeof(password), stdin) == NULL) {
        fprintf(stderr, "Error reading password\n");
        return EXIT_FAILURE;
    }
    
    // Remove newline character from input
    password[strcspn(password, "\n")] = 0;

    // Hash the password with the generated salt
    hash_password(password, salt, salt_length, password_hash);

    // Display salt and hash in hexadecimal
    printf("Salt: ");
    for (size_t i = 0; i < salt_length; i++) {
        printf("%02x", salt[i]);
    }
    printf("\n");

    printf("Hash: ");
    for (size_t i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", password_hash[i]);
    }
    printf("\n");

    // To verify, ask for the password again
    char password_verify[100];
    printf("Re-enter your password to verify: ");
    if (fgets(password_verify, sizeof(password_verify), stdin) == NULL) {
        fprintf(stderr, "Error reading password\n");
        return EXIT_FAILURE;
    }

    // Remove newline character from input
    password_verify[strcspn(password_verify, "\n")] = 0;

    // Verify the password
    if (verify_password(password_verify, salt, salt_length, password_hash)) {
        printf("Password verification successful!\n");
    } else {
        printf("Password verification failed!\n");
    }

    return EXIT_SUCCESS;
}