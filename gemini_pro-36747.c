//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define ENCRYPT_KEY "n8U9p3f(^3"

void encrypt(char *plaintext, char *ciphertext);
void decrypt(char *ciphertext, char *plaintext);
void log_entry(char *entry);

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Create a buffer to store the user's input.
  char input[1024];

  // Get the user's input.
  printf("Enter your diary entry: ");
  fgets(input, sizeof(input), stdin);

  // Encrypt the user's input.
  char ciphertext[1024];
  encrypt(input, ciphertext);

  // Log the encrypted entry.
  log_entry(ciphertext);

  return 0;
}

void encrypt(char *plaintext, char *ciphertext) {
  // Get the length of the plaintext.
  int len = strlen(plaintext);

  // Create a buffer to store the encrypted text.
  char encrypted[len + 1];

  // Initialize the encryption key.
  char key[] = ENCRYPT_KEY;
  int key_len = strlen(key);

  // Encrypt the plaintext.
  for (int i = 0; i < len; i++) {
    encrypted[i] = plaintext[i] ^ key[i % key_len];
  }

  // Terminate the encrypted text.
  encrypted[len] = '\0';

  // Copy the encrypted text to the ciphertext.
  strcpy(ciphertext, encrypted);
}

void decrypt(char *ciphertext, char *plaintext) {
  // Get the length of the ciphertext.
  int len = strlen(ciphertext);

  // Create a buffer to store the decrypted text.
  char decrypted[len + 1];

  // Initialize the encryption key.
  char key[] = ENCRYPT_KEY;
  int key_len = strlen(key);

  // Decrypt the ciphertext.
  for (int i = 0; i < len; i++) {
    decrypted[i] = ciphertext[i] ^ key[i % key_len];
  }

  // Terminate the decrypted text.
  decrypted[len] = '\0';

  // Copy the decrypted text to the plaintext.
  strcpy(plaintext, decrypted);
}

void log_entry(char *entry) {
  // Open the log file.
  FILE *log = fopen("diary.log", "a");

  // Write the entry to the log file.
  fprintf(log, "%s\n", entry);

  // Close the log file.
  fclose(log);
}