//GEMINI-pro DATASET v1.0 Category: Password management ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 256

typedef struct {
  char username[MAX_PASSWORD_LENGTH];
  char password[MAX_PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
  if (num_passwords >= MAX_PASSWORDS) {
    printf("Error: Too many passwords!\n");
    return;
  }

  strcpy(passwords[num_passwords].username, username);
  strcpy(passwords[num_passwords].password, password);
  num_passwords++;
}

char *get_password(char *username) {
  for (int i = 0; i < num_passwords; i++) {
    if (strcmp(passwords[i].username, username) == 0) {
      return passwords[i].password;
    }
  }

  return NULL;
}

int main() {
  // Add some sample passwords.
  add_password("alice", "secret");
  add_password("bob", "password");
  add_password("charlie", "12345");

  // Get the password for a user.
  char *password = get_password("alice");
  if (password == NULL) {
    printf("Error: User not found!\n");
    return 1;
  }

  // Print the password.
  printf("Password: %s\n", password);

  return 0;
}