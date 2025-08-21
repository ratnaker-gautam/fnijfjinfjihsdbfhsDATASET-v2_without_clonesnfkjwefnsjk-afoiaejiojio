//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_PRIME 1000000

int is_prime(int n) {
  if (n <= 1) return 0;
  if (n <= 3) return 1;
  if (n % 2 == 0 || n % 3 == 0) return 0;
  int i = 5;
  while (i * i <= n) {
    if (n % i == 0 || n % (i + 2) == 0) return 0;
    i += 6;
  }
  return 1;
}

int gcd(int a, int b) {
  while (b) {
    int t = b;
    b = a % b;
    a = t;
  }
  return a;
}

int mod_pow(int base, int exponent, int modulus) {
  int result = 1;
  while (exponent > 0) {
    if (exponent % 2 == 1) result = (result * base) % modulus;
    base = (base * base) % modulus;
    exponent /= 2;
  }
  return result;
}

int main() {
  // Generate two large prime numbers
  int p = 0, q = 0;
  while (!p || !q || p == q) {
    p = rand() % MAX_PRIME;
    q = rand() % MAX_PRIME;
    if (!is_prime(p)) p = 0;
    if (!is_prime(q)) q = 0;
  }

  // Compute n = p * q
  int n = p * q;

  // Compute phi(n) = (p - 1) * (q - 1)
  int phi_n = (p - 1) * (q - 1);

  // Choose e such that 1 < e < phi(n) and gcd(e, phi(n)) = 1
  int e = 0;
  while (e <= 1 || e >= phi_n || gcd(e, phi_n) != 1) {
    e = rand() % (phi_n - 1) + 1;
  }

  // Compute d such that e * d = 1 (mod phi(n))
  int d = 0;
  for (int i = 1; i < phi_n; i++) {
    if ((e * i) % phi_n == 1) {
      d = i;
      break;
    }
  }

  // Print the public key (n, e) and the private key (n, d)
  printf("Public key: (%d, %d)\n", n, e);
  printf("Private key: (%d, %d)\n", n, d);

  // Get the message to encrypt
  char message[100];
  printf("Enter the message to encrypt: ");
  gets(message);

  // Encrypt the message using the public key
  int encrypted_message[strlen(message)];
  for (int i = 0; i < strlen(message); i++) {
    encrypted_message[i] = mod_pow((int)message[i], e, n);
  }

  // Print the encrypted message
  printf("Encrypted message: ");
  for (int i = 0; i < strlen(message); i++) {
    printf("%d ", encrypted_message[i]);
  }
  printf("\n");

  // Decrypt the message using the private key
  char decrypted_message[strlen(message)];
  for (int i = 0; i < strlen(message); i++) {
    decrypted_message[i] = (char)mod_pow(encrypted_message[i], d, n);
  }

  // Print the decrypted message
  printf("Decrypted message: %s\n", decrypted_message);

  return 0;
}