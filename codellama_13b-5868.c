//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>

int main() {
  char password[100];
  int password_len;
  int strength = 0;

  printf("Enter a password: ");
  fgets(password, 100, stdin);
  password_len = strlen(password);

  if (password_len < 8) {
    printf("Password too short!\n");
    return 1;
  }

  if (strchr(password, ' ') != NULL) {
    printf("Password contains spaces!\n");
    return 1;
  }

  if (strchr(password, '\n') != NULL) {
    printf("Password contains newline!\n");
    return 1;
  }

  for (int i = 0; i < password_len; i++) {
    if (isdigit(password[i])) {
      strength++;
    }
    if (isupper(password[i])) {
      strength++;
    }
    if (islower(password[i])) {
      strength++;
    }
    if (ispunct(password[i])) {
      strength++;
    }
  }

  if (strength < 3) {
    printf("Password too weak!\n");
    return 1;
  }

  printf("Password strength: %d\n", strength);
  return 0;
}