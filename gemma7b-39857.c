//Gemma-7B DATASET v1.0 Category: Password management ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password {
  char *name;
  char *password;
  int used;
} Password;

Password passwords[MAX_PASSWORDS];

void generate_passwords() {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i].name = malloc(20);
    passwords[i].password = malloc(20);
    passwords[i].used = 0;
  }
}

void add_password(char *name, char *password) {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].used == 0) {
      passwords[i].name = strdup(name);
      passwords[i].password = strdup(password);
      passwords[i].used = 1;
      return;
    }
  }

  printf("Error: No more passwords can be added.\n");
}

void print_passwords() {
  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].used) {
      printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].password);
    }
  }
}

int main() {
  generate_passwords();
  add_password("John Doe", "Secret123");
  add_password("Jane Doe", "Secret456");
  print_passwords();

  return 0;
}