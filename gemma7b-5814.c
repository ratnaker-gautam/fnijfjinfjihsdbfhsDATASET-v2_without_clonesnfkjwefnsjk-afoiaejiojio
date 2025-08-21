//Gemma-7B DATASET v1.0 Category: Password management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password {
  char *name;
  char *password;
  int valid;
} Password;

void initialize_passwords(Password *passwords) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i].name = NULL;
    passwords[i].password = NULL;
    passwords[i].valid = 0;
  }
}

void add_password(Password *passwords) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (!passwords[i].valid) {
      passwords[i].name = malloc(20);
      passwords[i].password = malloc(64);
      passwords[i].valid = 1;
      return;
    }
  }

  printf("Error: No more passwords can be added.\n");
  return;
}

int main() {
  Password passwords[MAX_PASSWORDS];
  initialize_passwords(passwords);

  add_password(passwords);
  add_password(passwords);
  add_password(passwords);

  printf("Password list:\n");
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].valid) {
      printf("%s: %s\n", passwords[i].name, passwords[i].password);
    }
  }

  return 0;
}