//Gemma-7B DATASET v1.0 Category: Password management ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define PASSWORD_LENGTH 20

struct password_t {
  char *name;
  char *password;
  int used;
};

void generate_passwords(struct password_t *passwords) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i].name = malloc(PASSWORD_LENGTH);
    passwords[i].password = malloc(PASSWORD_LENGTH);
    passwords[i].used = 0;
  }
}

void set_password(struct password_t *passwords, char *name, char *password) {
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

char *get_password(struct password_t *passwords, char *name) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].name && strcmp(passwords[i].name, name) == 0) {
      return passwords[i].password;
    }
  }

  printf("Error: Password not found.\n");
  return NULL;
}

int main() {
  struct password_t passwords[MAX_PASSWORDS];
  generate_passwords(passwords);

  set_password(passwords, "John Doe", "Secret");
  set_password(passwords, "Jane Doe", "Another secret");

  char *password = get_password(passwords, "John Doe");
  if (password) {
    printf("Your password is: %s\n", password);
  }

  return 0;
}