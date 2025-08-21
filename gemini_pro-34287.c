//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/bn.h>
#include <openssl/rsa.h>

// Define the public key file name.
#define PUBLIC_KEY_FILE "public.pem"

// Define the private key file name.
#define PRIVATE_KEY_FILE "private.pem"

// Define the message to be encrypted.
#define MESSAGE "Hello, world!"

int main() {
  // Generate a 2048-bit RSA key pair.
  RSA *keypair = RSA_generate_key(2048, RSA_F4, NULL, NULL);

  // Write the public key to a file.
  FILE *public_key_file = fopen(PUBLIC_KEY_FILE, "w");
  PEM_write_RSA_PUBKEY(public_key_file, keypair);
  fclose(public_key_file);

  // Write the private key to a file.
  FILE *private_key_file = fopen(PRIVATE_KEY_FILE, "w");
  PEM_write_RSAPrivateKey(private_key_file, keypair, NULL, NULL, 0, NULL, NULL);
  fclose(private_key_file);

  // Encrypt the message using the public key.
  int encrypted_length = RSA_size(keypair);
  unsigned char *encrypted_message = malloc(encrypted_length);
  RSA_public_encrypt(strlen(MESSAGE), (unsigned char *)MESSAGE, encrypted_message,
                     keypair, RSA_PKCS1_OAEP_PADDING);

  // Decrypt the message using the private key.
  unsigned char *decrypted_message = malloc(encrypted_length);
  RSA_private_decrypt(encrypted_length, encrypted_message, decrypted_message,
                      keypair, RSA_PKCS1_OAEP_PADDING);

  // Print the decrypted message.
  printf("Decrypted message: %s\n", decrypted_message);

  // Free the allocated memory.
  free(encrypted_message);
  free(decrypted_message);

  // Free the RSA key pair.
  RSA_free(keypair);

  return 0;
}