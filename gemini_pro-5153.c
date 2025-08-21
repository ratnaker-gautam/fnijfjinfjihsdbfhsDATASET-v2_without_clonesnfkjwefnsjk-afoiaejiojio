//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define PASSWORD_LENGTH 16

char *generate_password(void) {
  int i;
  char *password;

  /* Allocate memory for the password. */
  password = malloc(PASSWORD_LENGTH + 1);
  if (password == NULL) {
    return NULL;
  }

  /* Initialize the random number generator. */
  srand(time(NULL) ^ getpid());

  /* Generate a random password. */
  for (i = 0; i < PASSWORD_LENGTH; i++) {
    password[i] = (rand() % 94) + 33;
  }

  /* Null-terminate the password. */
  password[PASSWORD_LENGTH] = '\0';

  /* Return the password. */
  return password;
}

int main(void) {
  char *password;

  /* Generate a random password. */
  password = generate_password();
  if (password == NULL) {
    return EXIT_FAILURE;
  }

  /* Print the password to the console. */
  printf("Password: %s\n", password);

  /* Free the memory allocated for the password. */
  free(password);

  return EXIT_SUCCESS;
}