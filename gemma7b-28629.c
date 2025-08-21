//Gemma-7B DATASET v1.0 Category: Password management ; Style: modular
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password {
  char name[256];
  char password[256];
  int used;
} Password;

Password passwords[MAX_PASSWORDS];

void add_password(char *name, char *password) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].used == 0) {
      strcpy(passwords[i].name, name);
      strcpy(passwords[i].password, password);
      passwords[i].used = 1;
      return;
    }
  }

  printf("Error: No more passwords can be added.\n");
}

char *get_password(char *name) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (strcmp(passwords[i].name, name) == 0) {
      return passwords[i].password;
    }
  }

  return NULL;
}

int main() {
  add_password("John Doe", "Secret1");
  add_password("Jane Doe", "Secret2");

  char *password = get_password("John Doe");

  if (password) {
    printf("Password for John Doe: %s\n", password);
  } else {
    printf("Error: No password found for John Doe.\n");
  }

  return 0;
}