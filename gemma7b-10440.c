//Gemma-7B DATASET v1.0 Category: Password management ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 255

typedef struct Password {
  char *name;
  char *password;
  int flags;
} Password;

int main() {
  Password passwords[MAX_PASSWORDS];
  int num_passwords = 0;

  for (int i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i].name = NULL;
    passwords[i].password = NULL;
    passwords[i].flags = 0;
  }

  while (1) {
    char command[MAX_PASSWORD_LENGTH];
    printf("Enter command (add, list, delete, exit): ");
    scanf("%s", command);

    switch (command[0]) {
      case 'a':
        add_password(passwords, &num_passwords);
        break;
      case 'l':
        list_passwords(passwords, num_passwords);
        break;
      case 'd':
        delete_password(passwords, &num_passwords);
        break;
      case 'e':
        exit(0);
    }
  }

  return 0;
}

void add_password(Password *passwords, int *num_passwords) {
  if (*num_passwords >= MAX_PASSWORDS) {
    printf("Error: maximum number of passwords exceeded.\n");
    return;
  }

  passwords[*num_passwords].name = malloc(MAX_PASSWORD_LENGTH);
  passwords[*num_passwords].password = malloc(MAX_PASSWORD_LENGTH);
  passwords[*num_passwords].flags = 0;

  printf("Enter password name: ");
  scanf("%s", passwords[*num_passwords].name);

  printf("Enter password: ");
  scanf("%s", passwords[*num_passwords].password);

  (*num_passwords)++;
}

void list_passwords(Password *passwords, int num_passwords) {
  for (int i = 0; i < num_passwords; i++) {
    if (passwords[i].name) {
      printf("%s: %s\n", passwords[i].name, passwords[i].password);
    }
  }
}

void delete_password(Password *passwords, int *num_passwords) {
  char password_name[MAX_PASSWORD_LENGTH];

  printf("Enter password name: ");
  scanf("%s", password_name);

  for (int i = 0; i < num_passwords; i++) {
    if (passwords[i].name && strcmp(passwords[i].name, password_name) == 0) {
      free(passwords[i].name);
      free(passwords[i].password);
      passwords[i].name = NULL;
      passwords[i].password = NULL;
      (*num_passwords)--;
      break;
    }
  }

  if (num_passwords == 0) {
    printf("Error: no passwords to delete.\n");
  }
}