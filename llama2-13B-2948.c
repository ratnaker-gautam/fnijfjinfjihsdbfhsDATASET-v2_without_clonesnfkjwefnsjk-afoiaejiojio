//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Global variables
char passwords[MAX_PASSWORDS][20];
int attempts[MAX_PASSWORDS];
int current_password;

void init_passwords() {
  int i;
  for (i = 0; i < MAX_PASSWORDS; i++) {
    passwords[i][0] = '\0';
    attempts[i] = 0;
  }
}

void add_password(char *password) {
  int i;
  for (i = 0; i < MAX_PASSWORDS; i++) {
    if (strcmp(password, passwords[i]) == 0) {
      break;
    }
  }
  if (i == MAX_PASSWORDS) {
    printf("Password already exists! Choose a different one.\n");
    return;
  }
  strcpy(passwords[i], password);
  attempts[i] = 0;
}

void login(char *password) {
  int i;
  for (i = 0; i < MAX_PASSWORDS; i++) {
    if (strcmp(password, passwords[i]) == 0) {
      break;
    }
  }
  if (i == MAX_PASSWORDS) {
    printf("Invalid password! Please try again.\n");
    return;
  }
  if (attempts[i] >= MAX_ATTEMPTS) {
    printf("Too many attempts! Account locked.\n");
    return;
  }
  attempts[i]++;
  current_password = passwords[i];
  printf("Logged in as %s\n", current_password);
}

void logout() {
  current_password = "";
  printf("Logged out\n");
}

int main() {
  init_passwords();
  while (1) {
    char password[20];
    printf("Password: ");
    fgets(password, 20, stdin);
    login(password);
  }
  return 0;
}