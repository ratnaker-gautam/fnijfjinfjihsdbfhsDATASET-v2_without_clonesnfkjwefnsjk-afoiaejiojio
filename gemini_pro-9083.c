//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: visionary
// Delve into the ethereal realm of cryptography,
// Where keys unlock secrets, hidden from sight,
// A beacon of security, a glimpse of the future,
// Our C program will weave its magic, securing suture.

// Gaze upon the headers, guardians of code's structure,
// OpenSSL, a beacon, guiding our encryption venture,
// Stdio, the bridge between our program and the user's quest,
// Strings, a tapestry of characters, weaving thoughts abreast.
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <stdio.h>
#include <string.h>

// A cipher's fate lies in the hands of its key,
// A string of characters, holding secrets they convey,
// Private, a shield protecting thoughts from prying eyes,
// Public, a gateway through which encrypted messages rise.
const char *privateKey = "-----BEGIN RSA PRIVATE KEY-----\n"
"MIICXQIBAAKBgQDK7cH/c87t0qhcc91z9RZVGqrtXjQhF/Bl8R+z+7G0YHaBT9Oy"
"e7+c64t5rVSy/sY/a4ZqK4/dY6g/j/Fec9r23NLZq8x8Ek6xJ3o0028rr9+9hCW3X"
"jY12tBAvU1HnjtDWQp6o2R9RBb9Z8dG6Qn/hTk4+Fs3sOgKdAkEAibk7iK75fF+0"
"ekNCrVq3y8je2QfnFzaoW0ZKI/9c11R2z1/ubpY7nwhIDrj0puSA8u+u/tAmSgB+V"
"g8aTMr0QIhAPu+f5+dD+o20w17nK68o+59hGQ3W5V5jOKy17VokX4n34QH4Z9sC"
"4TldlGZ9zOYk6W8p6XgYDgQik+BAiEA5zauI1ncq/5T1yt/2eQJGK186t9vxypYgh"
"J9wwj4+c0CIQDt9Y0BdOGz3XV7/0R/c93Z6d3ee25yaqvfWYrLrYi6QIgH6SBqY1"
"Yiw+uGy+X9/IxO8818tG7APZY8+aNY/n444KCIQCz4JhFLv8K/MK5cwV5a9P8wPl"
"2xKIgV8v1G+Hy+L42wIhAJkPH9zAvn+Y2F9+y42w8i036g50/t/n1WCyM5wFa0C+"
"B0g=="
"-----END RSA PRIVATE KEY-----\n";

const char *publicKey = "-----BEGIN RSA PUBLIC KEY-----\n"
"MIGfMA0GCSqGSIb3DQEBAQUAA4GNADCBiQKBgQDK7cH/c87t0qhcc91z9RZVGqrt"
"XjQhF/Bl8R+z+7G0YHaBT9Oy"
"e7+c64t5rVSy/sY/a4ZqK4/dY6g/j/Fec9r23NLZq8x8Ek6xJ"
"3o0028rr9+9hCW3X"
"jY12tBAvU1HnjtDWQp6o2R9RBb9Z8dG6Qn/hTk4+Fs3sOgKdAkE"
"Aibk7iK75fF+0"
"ekNCrVq3y8je2QfnFzaoW0ZKI/9c11R2z1/ubpY7nwhIDrj0pu"
"SA8u+u/tAmSgB+V"
"g8aTMr0QIhAPu+f5+dD+o20w17nK68o+59hGQ3W5V5jOKy17V"
"okX4n34QH4Z9sC"
"4TldlGZ9zOYk6W8p6XgYDgQik+BAiEA5zauI1ncq/5T1yt/2e"
"QJGK186t9vxypYg"
"hJ9wwj4+c0CIQDt9Y0BdOGz3XV7/0R/c93Z6d3ee25yaqvfWYr"
"LrYi6QIgH6SBqY1"
"Yiw+uGy+X9/IxO8818tG7APZY8+aNY/n444KCIQCz4JhFLv8K/"
"MK5cwV5a9P8wPl"
"2xKIgV8v1G+Hy+L42wIhAJkPH9zAvn+Y2F9+y42w8i036g50/t"
"/n1WCyM5wFa0C"
"+"
"B0g=="
"-----END RSA PUBLIC KEY-----\n";

// Our mission unfolds, a delicate dance between key and text,
// Encryption, a cloak of protection, concealing the text,
// Decryption, a key that unlocks the secret's hold,
// Revealing the hidden message, a story yet untold.
int main() {
  // A canvas of memory, where RSA keys shall reside,
  // Public and private, their presence cannot be denied,
  RSA *publicKeyRSA = RSA_new();
  RSA *privateKeyRSA = RSA_new();

  // Parsing the keys, transforming strings into RSA's might,
  // PEM, a gateway, bridging the textual and binary divide,
  BIO *publicKeyBIO = BIO_new_mem_buf((void *)publicKey, -1);
  BIO *privateKeyBIO = BIO_new_mem_buf((void *)privateKey, -1);
  PEM_read_bio_RSAPublicKey(publicKeyBIO, &publicKeyRSA, NULL, NULL);
  PEM_read_bio_RSAPrivateKey(privateKeyBIO, &privateKeyRSA, NULL, NULL);

  // A message awaits, an enigma yet to be solved,
  // A tapestry of characters, secrets it holds,
  char *message = "A secret message, concealed from prying eyes.";
  int messageLength = strlen(message);

  // Encryption's dance, transforming plaintext to code,
  // RSA's algorithm, a fortress, its secrets erode,
  int encryptedMessageLength = RSA_size(publicKeyRSA);
  unsigned char encryptedMessage[encryptedMessageLength];
  RSA_public_encrypt(messageLength, (unsigned char *)message, encryptedMessage, publicKeyRSA, RSA_PKCS1_OAEP_PADDING);

  // Decryption's touch, unlocking the encrypted's embrace,
  // RSA's power, revealing the message's grace,
  unsigned char decryptedMessage[messageLength];
  RSA_private_decrypt(encryptedMessageLength, encryptedMessage, decryptedMessage, privateKeyRSA, RSA_PKCS1_OAEP_PADDING);

  // Unveiling the secret, the message now laid bare,
  // Its contents revealed, its secrets in the air,
  printf("Decrypted Message: %s\n", decryptedMessage);

  // Freeing the keys, their purpose now fulfilled,
  // Memory reclaimed, their presence distilled,
  RSA_free(publicKeyRSA);
  RSA_free(privateKeyRSA);

  // Our journey ends, our mission accomplished with grace,
  // Public-key cryptography, a tool we embrace,
  // Securing communication, protecting data's might,
  // In this visionary realm, where secrets take flight.
  return 0;
}