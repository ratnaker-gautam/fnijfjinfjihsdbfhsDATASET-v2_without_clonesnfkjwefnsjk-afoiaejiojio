//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 1024
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
  unsigned char key[MAX_KEY_LENGTH];
  unsigned int key_length;
  unsigned char message[MAX_MESSAGE_LENGTH];
  unsigned int message_length;
} encryption_context;

void generate_random_key(unsigned char *key, unsigned int key_length) {
  for (unsigned int i = 0; i < key_length; i++) {
    key[i] = rand() % 256;
  }
}

void encrypt(encryption_context *ctx) {
  for (unsigned int i = 0; i < ctx->message_length; i++) {
    ctx->message[i] ^= ctx->key[i % ctx->key_length];
  }
}

void decrypt(encryption_context *ctx) {
  for (unsigned int i = 0; i < ctx->message_length; i++) {
    ctx->message[i] ^= ctx->key[i % ctx->key_length];
  }
}

void print_key(unsigned char *key, unsigned int key_length) {
  for (unsigned int i = 0; i < key_length; i++) {
    printf("%02x", key[i]);
  }
  printf("\n");
}

void print_message(unsigned char *message, unsigned int message_length) {
  for (unsigned int i = 0; i < message_length; i++) {
    printf("%c", message[i]);
  }
  printf("\n");
}

int main() {
  encryption_context ctx;

  // Generate a random key
  generate_random_key(ctx.key, MAX_KEY_LENGTH);

  // Get the message from the user
  printf("Enter the message to encrypt: ");
  fgets(ctx.message, MAX_MESSAGE_LENGTH, stdin);
  ctx.message_length = strlen(ctx.message);

  // Encrypt the message
  encrypt(&ctx);

  // Print the encrypted message
  printf("Encrypted message: ");
  print_message(ctx.message, ctx.message_length);

  // Decrypt the message
  decrypt(&ctx);

  // Print the decrypted message
  printf("Decrypted message: ");
  print_message(ctx.message, ctx.message_length);

  return 0;
}