//Gemma-7B DATASET v1.0 Category: Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void main() {
  system("clear");
  printf("Welcome to the Shannon Machine!\n");
  printf("Please select an option:\n");
  printf("1. Encrypt a message\n");
  printf("2. Decrypt a message\n");
  printf("3. Exit\n");

  int choice = 0;
  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Enter your message: ");
      char message[100];
      scanf("%s", message);
      encrypt(message);
      break;
    case 2:
      printf("Enter the encrypted message: ");
      char encrypted_message[100];
      scanf("%s", encrypted_message);
      decrypt(encrypted_message);
      break;
    case 3:
      exit(0);
    default:
      printf("Invalid choice.\n");
  }

  return 0;
}

void encrypt(char *message) {
  char key[26] = "SECRET KEY";
  int i = 0;
  for (i = 0; message[i] != '\0'; i++) {
    message[i] = (message[i] - 'a' + key[i % 26]) % 26 + 'a';
  }
}

void decrypt(char *encrypted_message) {
  char key[26] = "SECRET KEY";
  int i = 0;
  for (i = 0; encrypted_message[i] != '\0'; i++) {
    encrypted_message[i] = (encrypted_message[i] - 'a' - key[i % 26]) % 26 + 'a';
  }
}