//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of the plaintext and ciphertext
#define MAX_LENGTH 1024

// Define the public key
unsigned long long int e = 65537;

// Define the modulus
unsigned long long int n = 15226050279225333605356183781326374297180681149613806886579049230967640201361;

// Define the private key
unsigned long long int d = 56729349509960300307203972480156782192788415469970781283238046555506554752169;

// Encrypt the plaintext using the public key
unsigned long long int encrypt(unsigned long long int m) {
  return (unsigned long long int)pow(m, e) % n;
}

// Decrypt the ciphertext using the private key
unsigned long long int decrypt(unsigned long long int c) {
  return (unsigned long long int)pow(c, d) % n;
}

int main() {
  // Get the plaintext from the user
  char plaintext[MAX_LENGTH];
  printf("Enter the plaintext: ");
  scanf("%s", plaintext);

  // Convert the plaintext to an integer
  unsigned long long int m = 0;
  for (int i = 0; i < strlen(plaintext); i++) {
    m = m * 256 + (unsigned long long int)plaintext[i];
  }

  // Encrypt the plaintext using the public key
  unsigned long long int c = encrypt(m);

  // Print the ciphertext
  printf("Ciphertext: %llu\n", c);

  // Decrypt the ciphertext using the private key
  unsigned long long int m2 = decrypt(c);

  // Convert the decrypted ciphertext to a string
  char decrypted_plaintext[MAX_LENGTH];
  for (int i = 0; i < strlen(plaintext); i++) {
    decrypted_plaintext[i] = (char)(m2 % 256);
    m2 = m2 / 256;
  }

  // Print the decrypted plaintext
  printf("Decrypted plaintext: %s\n", decrypted_plaintext);

  return 0;
}