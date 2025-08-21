//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000
#define PRIME_NUMBER 31
#define MAX_NUMBER_OF_KEYS 10

// Structure for public and private keys
struct Key {
  int prime;
  int base;
};

// Function to generate a random prime number
int generatePrime() {
  int num = rand() % MAX_NUMBER_OF_KEYS + 1;
  while (num % 2 == 0) {
    num++;
  }
  return num;
}

// Function to generate public and private keys
void generateKeys(struct Key* publicKey, struct Key* privateKey) {
  int prime = generatePrime();
  int base = (int)pow(2, prime - 1) % (PRIME_NUMBER - 1);

  publicKey->prime = prime;
  publicKey->base = base;

  privateKey->prime = prime;
  privateKey->base = (int)pow(base, -1) % (PRIME_NUMBER - 1);
}

// Function to encrypt a message using the public key
void encryptMessage(char* message, struct Key* publicKey) {
  int len = strlen(message);
  char* encryptedMessage = (char*)malloc(len + 1);

  for (int i = 0; i < len; i++) {
    encryptedMessage[i] = (int)message[i] + publicKey->base;
  }

  encryptedMessage[len] = '\0';

  printf("Encrypted message: %s\n", encryptedMessage);
}

// Function to decrypt a message using the private key
void decryptMessage(char* message, struct Key* privateKey) {
  int len = strlen(message);
  char* decryptedMessage = (char*)malloc(len + 1);

  for (int i = 0; i < len; i++) {
    decryptedMessage[i] = (int)message[i] - privateKey->base;
  }

  decryptedMessage[len] = '\0';

  printf("Decrypted message: %s\n", decryptedMessage);
}

// Main function
int main() {
  // Generate keys
  struct Key publicKey;
  struct Key privateKey;
  generateKeys(&publicKey, &privateKey);

  // Encrypt a message
  char* message = "Hello, World!";
  encryptMessage(message, &publicKey);

  // Decrypt the encrypted message
  decryptMessage(message, &privateKey);

  return 0;
}