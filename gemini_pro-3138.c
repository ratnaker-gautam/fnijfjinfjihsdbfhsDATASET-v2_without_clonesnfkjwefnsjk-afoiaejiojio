//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WATSON "Elementary, my dear Watson!"
#define HOLMES "Quite so, Holmes."

// The Great Substitution Cipher
char substitute(char c, int key) {
  if (c >= 'a' && c <= 'z') {
    return (c - 'a' + key) % 26 + 'a';
  } else if (c >= 'A' && c <= 'Z') {
    return (c - 'A' + key) % 26 + 'A';
  } else {
    return c;
  }
}

// The Dancing Caesar Cipher
char caesar(char c, int key) {
  return (c + key) % 128;
}

// The Enigmatic Enigma Cipher
char enigma(char c, char key) {
  return c ^ key;
}

// The Baker Street Irregulars Cipher
char irregulars(char c) {
  return (c - 32) % 128;
}

// The Moriarty Cipher
char moriarty(char c) {
  return ~c;
}

// The Best of Sherlock Holmes Cipher
char holmes(char c) {
  return substitute(c, 7) ^ caesar(c, 13) ^ moriarty(c);
}

int main() {
  // Watson's message
  char message[] = WATSON;

  // Holmes's key
  char key = HOLMES[0];

  // Encrypt the message using Holmes's cipher
  for (int i = 0; i < strlen(message); i++) {
    message[i] = holmes(message[i]);
  }

  // Print the encrypted message
  printf("My dear Watson, the message is now: %s\n", message);

  // Decrypt the message
  for (int i = 0; i < strlen(message); i++) {
    message[i] = holmes(message[i]);
  }

  // Print the decrypted message
  printf("Elementary, my dear Sherlock! The message is: %s\n", message);

  return 0;
}