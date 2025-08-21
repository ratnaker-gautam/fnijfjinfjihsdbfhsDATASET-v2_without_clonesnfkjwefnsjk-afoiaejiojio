//MISTRAL-7B DATASET v1.0 Category: Cryptography Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#define KEY_LENGTH 25
#define ALPHABET_SIZE 26

char key[KEY_LENGTH];
char encrypted_text[1000];
char decrypted_text[1000];

void generate_key(int n) {
  int i, j;
  for (i = 0; i < n; i++) {
    key[i] = 'A' + (rand() % ALPHABET_SIZE);
    for (j = 0; j < i; j++) {
      while (key[i] == key[j]) {
        key[i] = 'A' + (rand() % ALPHABET_SIZE);
      }
    }
  }
}

void encrypt(char *plain_text) {
  int i, j;
  for (i = 0; i < strlen(plain_text); i++) {
    j = (int)plain_text[i] - 65;
    encrypted_text[i] = key[(j + (int)key[0] - 65) % KEY_LENGTH];
  }
  encrypted_text[strlen(plain_text)] = '\0';
}

void decrypt(char *encrypted_message) {
  int i, j;
  for (i = 0; i < strlen(encrypted_message); i++) {
    j = (int)encrypted_message[i] - 65;
    decrypted_text[i] = key[(j - (int)key[0] + KEY_LENGTH) % KEY_LENGTH];
  }
  decrypted_text[strlen(encrypted_message)] = '\0';
}

int main() {
  srand(time(NULL));
  generate_key(KEY_LENGTH);
  printf("Sherlock's Secret Key: %s\n", key);
  char plain_text[100] = "Dr.Watsonisastalwartdoctorandafriend.";
  printf("Original Text: %s\n", plain_text);
  strcpy(encrypted_text, plain_text);
  encrypt(encrypted_text);
  printf("Encrypted Text: %s\n", encrypted_text);
  decrypt(encrypted_text);
  printf("Decrypted Text: %s\n", decrypted_text);
  return 0;
}