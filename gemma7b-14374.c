//Gemma-7B DATASET v1.0 Category: Password management ; Style: portable
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10
#define PASSWORD_LENGTH 20

typedef struct Password {
  char *name;
  char *password;
  int used;
} Password;

void generate_passwords(Password *passwords) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i].name = malloc(PASSWORD_LENGTH);
    passwords[i].password = malloc(PASSWORD_LENGTH);
    passwords[i].used = 0;
  }
}

void set_password(Password *passwords, char *name, char *password) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].name == NULL) {
      passwords[i].name = strdup(name);
      passwords[i].password = strdup(password);
      passwords[i].used = 1;
      return;
    }
  }

  printf("Error: No more passwords can be stored.\n");
}

char *get_password(Password *passwords, char *name) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].name && strcmp(passwords[i].name, name) == 0) {
      return passwords[i].password;
    }
  }

  return NULL;
}

int main() {
  Password passwords[MAX_PASSWORDS];
  generate_passwords(passwords);

  set_password(passwords, "John Doe", "Secret123");
  set_password(passwords, "Jane Doe", "Secret456");

  char *password = get_password(passwords, "John Doe");
  if (password) {
    printf("Password for John Doe: %s\n", password);
  } else {
    printf("Error: No password found for John Doe.\n");
  }

  return 0;
}