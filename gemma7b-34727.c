//Gemma-7B DATASET v1.0 Category: Password management ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

int main() {
  system("/bin/clear");
  time_t t = time(NULL);
  char timestamp[20];
  strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&t));

  char username[20];
  printf("Enter username: ");
  scanf("%s", username);

  char password[20];
  printf("Enter password: ");
  scanf("%s", password);

  char salt[20];
  generateSalt(salt);

  char hashed_password[20];
  hashPassword(password, salt, hashed_password);

  char confirmation[20];
  printf("Enter confirmation: ");
  scanf("%s", confirmation);

  if (strcmp(hashed_password, confirmation) == 0) {
    printf("Password successfully changed.\n");
  } else {
    printf("Error: passwords do not match.\n");
  }

  return 0;
}

void generateSalt(char *salt) {
  srand(time(NULL));
  for (int i = 0; i < 20; i++) {
    salt[i] = (rand() % 2) ? 'a' + rand() % 26 : 'A' + rand() % 26;
  }
}

void hashPassword(char *password, char *salt, char *hashed_password) {
  for (int i = 0; i < 20; i++) {
    hashed_password[i] = password[i] ^ salt[i];
  }
}