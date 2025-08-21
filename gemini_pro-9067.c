//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the structure of a public key
typedef struct
{
  int n;
  int e;
} PublicKey;

// Define the structure of a private key
typedef struct
{
  int n;
  int d;
} PrivateKey;

// Generate a random prime number
int genPrime(int min, int max)
{
  int prime;
  do
  {
    prime = rand() % (max - min + 1) + min;
  } while (!isPrime(prime));
  return prime;
}

// Check if a number is prime
int isPrime(int num)
{
  if (num <= 1)
    return 0;
  for (int i = 2; i <= sqrt(num); i++)
  {
    if (num % i == 0)
      return 0;
  }
  return 1;
}

// Generate a public and private key pair
void genKeyPair(PublicKey *pubKey, PrivateKey *privKey)
{
  // Generate two random prime numbers
  int p = genPrime(100, 1000);
  int q = genPrime(100, 1000);

  // Compute the modulus
  pubKey->n = p * q;

  // Compute the public exponent
  pubKey->e = 65537; // A common choice

  // Compute the private exponent
  privKey->n = pubKey->n;
  int phi = (p - 1) * (q - 1);
  privKey->d = modInverse(pubKey->e, phi);
}

// Modular exponentiation
int modPow(int base, int exponent, int modulus)
{
  int result = 1;
  while (exponent > 0)
  {
    if (exponent % 2 == 1)
      result = (result * base) % modulus;
    base = (base * base) % modulus;
    exponent /= 2;
  }
  return result;
}

// Modular inverse using the extended Euclidean algorithm
int modInverse(int a, int m)
{
  int r0 = a, r1 = m, x0 = 1, x1 = 0, y0 = 0, y1 = 1;
  while (r1 != 0)
  {
    int q = r0 / r1;
    int temp = r0 - q * r1;
    r0 = r1;
    r1 = temp;
    temp = x0 - q * x1;
    x0 = x1;
    x1 = temp;
    temp = y0 - q * y1;
    y0 = y1;
    y1 = temp;
  }
  return (x0 + m) % m;
}

// Encrypt a message using the public key
int encrypt(int message, PublicKey *pubKey)
{
  return modPow(message, pubKey->e, pubKey->n);
}

// Decrypt a message using the private key
int decrypt(int ciphertext, PrivateKey *privKey)
{
  return modPow(ciphertext, privKey->d, privKey->n);
}

// Test the public-key algorithm with a message
int main()
{
  // Generate a public and private key pair
  PublicKey pubKey;
  PrivateKey privKey;
  genKeyPair(&pubKey, &privKey);

  // Encrypt the message
  int message = 12345;
  int ciphertext = encrypt(message, &pubKey);

  // Decrypt the ciphertext
  int decryptedMessage = decrypt(ciphertext, &privKey);

  // Verify that the decrypted message is the same as the original message
  if (decryptedMessage == message)
    printf("The message was successfully encrypted and decrypted!\n");
  else
    printf("Error: The message was not successfully decrypted.\n");

  return 0;
}