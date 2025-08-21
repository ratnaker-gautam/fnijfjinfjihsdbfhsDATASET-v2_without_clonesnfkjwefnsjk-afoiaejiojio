//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Romeo and Juliet
// A tale of two algorithms, so fair and bright,
// One Montague, one Capulet, their keys in sight.

#include <stdio.h>
#include <stdlib.h>

// Romeo's public key,
// With a mighty sword, he'll unlock the secrets concealed.
typedef struct Romeo {
  int e;  // Public exponent
  int n;  // Modulus
} Romeo;

// Juliet's private key,
// Her heart's desire, hidden from the world's eye.
typedef struct Juliet {
  int d;  // Private exponent
  int n;  // Modulus
} Juliet;

// Friar Laurence's helper,
// Transforming messages with a mathematical flair.
int modular_pow(int base, int exponent, int modulus) {
  int result = 1;
  while (exponent > 0) {
    if (exponent % 2 == 1) {
      result = (result * base) % modulus;
    }
    base = (base * base) % modulus;
    exponent /= 2;
  }
  return result;
}

// Romeo's sonnet, encrypted by his public key,
// A sweet message, for Juliet's eyes to see.
int encrypt(Romeo *romeo, int message) {
  return modular_pow(message, romeo->e, romeo->n);
}

// Juliet's reply, decrypted by her private key,
// A secret shared, between two hearts on the sly.
int decrypt(Juliet *juliet, int ciphertext) {
  return modular_pow(ciphertext, juliet->d, juliet->n);
}

// The lovers' meeting, in the realm of code,
// Where algorithms intertwine, as their destinies unfold.
int main() {
  // Romeo's public key, for the world to behold.
  Romeo romeo = {5, 23};

  // Juliet's private key, a secret she'll hold.
  Juliet juliet = {11, 23};

  // Romeo's sonnet, wrapped in numbers so sweet,
  // A message of love, that only Juliet can meet.
  int sonnet = 12;

  // Romeo's encryption, a dance of digits and dreams,
  // Transforming his sonnet into a code that gleams.
  int ciphertext = encrypt(&romeo, sonnet);

  // Juliet's decryption, a key to unlock her heart,
  // Revealing Romeo's sonnet, a treasure to start.
  int plaintext = decrypt(&juliet, ciphertext);

  // Their words exchanged, in the language of code,
  // A secret kept, in the realm of the loved.
  printf("Romeo's sonnet: %d\n", plaintext);
  return 0;
}