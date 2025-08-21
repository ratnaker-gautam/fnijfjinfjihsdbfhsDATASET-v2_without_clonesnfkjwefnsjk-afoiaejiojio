//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// our beloved prime numbers
#define P 11
#define Q 13

// generator of the cyclic group Z_PQ*
#define G 2

// the secret key of Alice
int a;

// the public key of Alice
int A;

// the secret key of Bob
int b;

// the public key of Bob
int B;

// the shared secret key
int K;

// the function to compute the modular exponentiation
int power_mod(int x, int y, int n) {
  int result = 1;
  x = x % n;
  while (y > 0) {
    if (y % 2 == 1) {
      result = (result * x) % n;
    }
    y = y / 2;
    x = (x * x) % n;
  }
  return result;
}

// the function to perform the key exchange
void key_exchange() {
  // Alice chooses her secret key a
  a = rand() % (P * Q - 1);

  // Alice computes her public key A
  A = power_mod(G, a, P * Q);

  // Bob chooses his secret key b
  b = rand() % (P * Q - 1);

  // Bob computes his public key B
  B = power_mod(G, b, P * Q);

  // Alice sends her public key A to Bob
  // Bob sends his public key B to Alice

  // Alice computes the shared secret key K
  K = power_mod(B, a, P * Q);

  // Bob computes the shared secret key K
  K = power_mod(A, b, P * Q);

  printf("The shared secret key is: %d\n", K);
}

int main() {
  // initialize the random number generator
  srand(time(NULL));

  // perform the key exchange
  key_exchange();

  return 0;
}