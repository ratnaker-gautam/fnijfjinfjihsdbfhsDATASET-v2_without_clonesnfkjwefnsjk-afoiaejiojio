//Gemma-7B DATASET v1.0 Category: Password management ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define MAX_PASSWORDS 10
#define PASSWORDS_FILE "passwords.txt"

typedef struct Password {
  char *name;
  char *password;
  int flags;
} Password;

int main() {
  Password passwords[MAX_PASSWORDS];
  int num_passwords = 0;
  char input[256];
  int i;

  // Read passwords from file
  read_passwords(passwords, &num_passwords);

  // Display passwords
  for (i = 0; i < num_passwords; i++) {
    printf("Name: %s\n", passwords[i].name);
    printf("Password: %s\n", passwords[i].password);
    printf("Flags: %d\n", passwords[i].flags);
    printf("\n");
  }

  // Get new password
  printf("Enter a new password: ");
  fgets(input, 256, stdin);

  // Add new password to file
  add_password(passwords, &num_passwords, input);

  return 0;
}

void read_passwords(Password *passwords, int *num_passwords) {
  FILE *fp;
  char line[256];
  int i = 0;

  fp = fopen(PASSWORDS_FILE, "r");
  if (fp == NULL) {
    return;
  }

  while (fgets(line, 256, fp) != NULL) {
    passwords[i].name = strdup(line);
    passwords[i].password = strdup(fgets(line, 256, fp));
    passwords[i].flags = atoi(fgets(line, 256, fp));
    i++;
  }

  *num_passwords = i;
  fclose(fp);
}

void add_password(Password *passwords, int *num_passwords, char *input) {
  FILE *fp;
  Password new_password;
  int i;

  new_password.name = strdup(input);
  new_password.password = strdup(input);
  new_password.flags = 0;

  passwords[*num_passwords] = new_password;
  (*num_passwords)++;

  fp = fopen(PASSWORDS_FILE, "w");
  if (fp == NULL) {
    return;
  }

  for (i = 0; i < *num_passwords; i++) {
    fprintf(fp, "%s\n", passwords[i].name);
    fprintf(fp, "%s\n", passwords[i].password);
    fprintf(fp, "%d\n", passwords[i].flags);
    fprintf(fp, "\n");
  }

  fclose(fp);
}