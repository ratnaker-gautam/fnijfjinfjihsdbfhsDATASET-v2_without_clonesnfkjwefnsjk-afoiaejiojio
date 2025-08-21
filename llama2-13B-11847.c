//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_LENGTH 16
#define MESSAGE_LENGTH 32

// Function to generate a random key
void generate_key(char *key) {
  int i;
  for (i = 0; i < KEY_LENGTH; i++) {
    key[i] = (char)rand() % 26 + 'A';
  }
}

// Function to encrypt the message
void encrypt_message(char *message, char *key) {
  int i, j, k;
  char c;
  for (i = 0; i < MESSAGE_LENGTH; i++) {
    c = message[i];
    j = (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c;
    k = (j >= 'a' && j <= 'z') ? (j - 'a' + 'A') : j;
    message[i] = k;
  }
}

// Function to decrypt the message
void decrypt_message(char *message, char *key) {
  int i, j, k;
  char c;
  for (i = 0; i < MESSAGE_LENGTH; i++) {
    c = message[i];
    j = (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c;
    k = (j >= 'a' && j <= 'z') ? (j - 'a' + 'A') : j;
    message[i] = c;
  }
}

int main() {
  char key[KEY_LENGTH];
  generate_key(key);
  char message[MESSAGE_LENGTH];
  int choice;

  do {
    printf("Welcome to the C Modern Encryption Program!\n");
    printf("Please enter a message (max 32 characters): ");
    fgets(message, MESSAGE_LENGTH, stdin);
    message[MESSAGE_LENGTH - 1] = '\0';

    printf("Please enter the encryption key (max 16 characters): ");
    fgets(key, KEY_LENGTH, stdin);
    key[KEY_LENGTH - 1] = '\0';

    printf("Do you want to encrypt (E) or decrypt (D)? ");
    scanf("%c", &choice);

    if (choice == 'E') {
      encrypt_message(message, key);
      printf("Encrypted message: %s\n", message);
    } else if (choice == 'D') {
      decrypt_message(message, key);
      printf("Decrypted message: %s\n", message);
    }
  } while (choice != 'E' && choice != 'D');

  return 0;
}