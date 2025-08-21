//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 16

char *generate_password() {
  char *password = malloc(PASSWORD_LENGTH + 1);
  if (password == NULL) {
    return NULL;
  }

  srand(time(NULL));

  for (int i = 0; i < PASSWORD_LENGTH; i++) {
    int type = rand() % 3;
    switch (type) {
      case 0:
        // Lowercase letter
        password[i] = 'a' + rand() % 26;
        break;
      case 1:
        // Uppercase letter
        password[i] = 'A' + rand() % 26;
        break;
      case 2:
        // Number
        password[i] = '0' + rand() % 10;
        break;
    }
  }

  password[PASSWORD_LENGTH] = '\0';

  return password;
}

int main() {
  char *password = generate_password();
  if (password == NULL) {
    fprintf(stderr, "Error: could not generate password\n");
    return EXIT_FAILURE;
  }

  printf("Password: %s\n", password);
  free(password);

  return EXIT_SUCCESS;
}