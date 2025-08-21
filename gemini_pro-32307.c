//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: artistic
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <stdio.h>
#include <string.h>

int main()
{
  // A canvas to draw our cryptographic masterpieces upon
  BIGNUM *p, *q, *n, *e, *d;
  BN_CTX *ctx;

  // A palette of colors, ready to be mixed and blended
  p = BN_new();
  q = BN_new();
  n = BN_new();
  e = BN_new();
  d = BN_new();
  ctx = BN_CTX_new();

  // Let's sketch out our primes, the foundation of our masterpiece
  BN_generate_prime(p, 512, 1, NULL, NULL, NULL, NULL);
  BN_generate_prime(q, 512, 1, NULL, NULL, NULL, NULL);

  // The canvas grows, as we multiply our primes to form n
  BN_mul(n, p, q, ctx);

  // Now, a stroke of inspiration: we choose our encryption exponent, e
  BN_set_word(e, 65537);

  // Time to unveil our masterpiece. We calculate d, our decryption exponent
  BN_mod_inverse(d, e, p, ctx);
  BN_mod_inverse(d, d, q, ctx);

  // Let's showcase our creation. First, we paint the keys in PEM format
  RSA *rsa = RSA_new();
  RSA_set0_key(rsa, n, e, d);
  BIO *bio = BIO_new(BIO_s_mem());
  PEM_write_bio_RSAPrivateKey(bio, rsa, NULL, NULL, 0, NULL, NULL);
  char *pem = malloc(BIO_pending(bio));
  BIO_read(bio, pem, BIO_pending(bio));

  // Now, we add the finishing touches, displaying our masterpiece to the world
  printf("Behold, our creation:\n\n%s\n\n", pem);

  // Cleanup, like a true artist, leaving our workspace spotless
  BN_free(p);
  BN_free(q);
  BN_free(n);
  BN_free(e);
  BN_free(d);
  BN_CTX_free(ctx);
  RSA_free(rsa);
  BIO_free(bio);
  free(pem);

  return 0;
}