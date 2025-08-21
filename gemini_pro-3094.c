//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: future-proof
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <stdio.h>
#include <stdlib.h>

// Error-handling macro
#define CHECK(expr)                                                                   \
  do {                                                                                 \
    if (!(expr)) {                                                                      \
      fprintf(stderr, "Error: %s\n", ERR_error_string(ERR_get_error(), NULL));        \
      exit(EXIT_FAILURE);                                                             \
    }                                                                                  \
  } while (0)

// Size of the initialization vector (IV)
#define IV_SIZE 16

// Size of the salt
#define SALT_SIZE 16

// Number of iterations for the key derivation function (KDF)
#define KDF_ITERATIONS 100000

// Key and initialization vector sizes in bytes
#define KEY_SIZE 32
#define IV_SIZE 16

// Function to generate a random salt
static void generate_salt(unsigned char *salt) {
  CHECK(RAND_bytes(salt, SALT_SIZE) == 1);
}

// Function to derive a key from a password and salt using the KDF
static void derive_key(const char *password, const unsigned char *salt, unsigned char *key) {
  PKCS5_PBKDF2_HMAC(password, strlen(password), salt, SALT_SIZE, KDF_ITERATIONS, EVP_sha256(),
                    KEY_SIZE, key);
}

// Function to encrypt data using AES-256-CBC
static void encrypt(const unsigned char *plaintext, size_t plaintext_len,
                    const unsigned char *key, const unsigned char *iv, unsigned char *ciphertext) {
  EVP_CIPHER_CTX *ctx;

  // Create a new cipher context
  ctx = EVP_CIPHER_CTX_new();
  CHECK(ctx != NULL);

  // Initialize the cipher context for encryption
  CHECK(EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv) == 1);

  // Update the cipher context with the plaintext
  CHECK(EVP_EncryptUpdate(ctx, ciphertext, &plaintext_len, plaintext, plaintext_len) == 1);

  // Finalize the encryption
  CHECK(EVP_EncryptFinal_ex(ctx, ciphertext + plaintext_len, &plaintext_len) == 1);

  // Clean up
  EVP_CIPHER_CTX_free(ctx);
}

// Function to decrypt data using AES-256-CBC
static void decrypt(const unsigned char *ciphertext, size_t ciphertext_len,
                    const unsigned char *key, const unsigned char *iv, unsigned char *plaintext) {
  EVP_CIPHER_CTX *ctx;

  // Create a new cipher context
  ctx = EVP_CIPHER_CTX_new();
  CHECK(ctx != NULL);

  // Initialize the cipher context for decryption
  CHECK(EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv) == 1);

  // Update the cipher context with the ciphertext
  CHECK(EVP_DecryptUpdate(ctx, plaintext, &ciphertext_len, ciphertext, ciphertext_len) == 1);

  // Finalize the decryption
  CHECK(EVP_DecryptFinal_ex(ctx, plaintext + ciphertext_len, &ciphertext_len) == 1);

  // Clean up
  EVP_CIPHER_CTX_free(ctx);
}

int main() {
  // Declare the password, plaintext, ciphertext, salt, key, and IV
  const char *password = "my_secret_password";
  unsigned char plaintext[] = "Hello, world!";
  unsigned char ciphertext[sizeof(plaintext) + IV_SIZE];
  unsigned char salt[SALT_SIZE];
  unsigned char key[KEY_SIZE];
  unsigned char iv[IV_SIZE];

  // Generate a random salt
  generate_salt(salt);

  // Derive the key from the password and salt
  derive_key(password, salt, key);

  // Generate a random IV
  CHECK(RAND_bytes(iv, IV_SIZE) == 1);

  // Encrypt the plaintext
  encrypt(plaintext, sizeof(plaintext), key, iv, ciphertext);

  // Decrypt the ciphertext
  decrypt(ciphertext, sizeof(ciphertext), key, iv, plaintext);

  // Print the plaintext
  printf("Plaintext: %s\n", plaintext);

  return EXIT_SUCCESS;
}