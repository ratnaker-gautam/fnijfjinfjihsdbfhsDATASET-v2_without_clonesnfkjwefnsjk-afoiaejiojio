//Gemma-7B DATASET v1.0 Category: Password management ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PASSWORDS 5
#define PASSWORDS_FILE "passwords.txt"

char passwords[MAX_PASSWORDS][100];
int current_password_index = -1;

void init_passwords() {
  FILE *fp = fopen(PASSWORDS_FILE, "r");
  if (fp) {
    int i = 0;
    char line[100];
    while (fgets(line, 100, fp) != NULL) {
      strcpy(passwords[i], line);
      i++;
    }
    fclose(fp);
    current_password_index = i - 1;
  } else {
    current_password_index = -1;
  }
}

void add_password(char *password) {
  if (current_password_index == MAX_PASSWORDS - 1) {
    return;
  }
  strcpy(passwords[current_password_index + 1], password);
  current_password_index++;
  save_passwords();
}

void save_passwords() {
  FILE *fp = fopen(PASSWORDS_FILE, "w");
  if (fp) {
    int i = 0;
    for (char *password = passwords[0]; password; password = passwords[i]) {
      fprintf(fp, "%s\n", password);
      i++;
    }
    fclose(fp);
  }
}

int main() {
  init_passwords();
  char password[100];
  printf("Enter a password: ");
  scanf("%s", password);
  add_password(password);
  printf("Password added successfully.\n");
  return 0;
}