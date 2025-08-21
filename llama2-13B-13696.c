//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSWORD_MAX_LENGTH 20
#define MAX_ATTEMPTS 3

// Funny passwords
#define FUNNY_PASSWORD1 "IAmSoSecure!"
#define FUNNY_PASSWORD2 "MyCatCanHasPasswords"
#define FUNNY_PASSWORD3 "IAmAraccoon!"

// Global variables
int attempts = 0;
char password[PASSWORD_MAX_LENGTH];

void initPasswords() {
  printf("Choose a funny password (or not, we won't judge): ");
  fgets(password, PASSWORD_MAX_LENGTH, stdin);
}

int checkPassword(char *password) {
  if (strcmp(password, FUNNY_PASSWORD1) == 0) {
    printf("Haha, you chose the funniest password ever! You win! :D\n");
    return 1;
  } else if (strcmp(password, FUNNY_PASSWORD2) == 0) {
    printf("Oh my cat, you're so close! But no, that's not correct either. :/ \n");
    return 0;
  } else if (strcmp(password, FUNNY_PASSWORD3) == 0) {
    printf("Wow, you're really on a roll! But no, that's not it either. :/ \n");
    return 0;
  } else {
    printf("Uh oh, it looks like you forgot your password... again. :/ \n");
    attempts++;
    if (attempts > MAX_ATTEMPTS) {
      printf("You've exceeded the maximum number of attempts! :O \n");
      exit(1);
    }
    return 0;
  }
}

int main() {
  initPasswords();
  while (1) {
    printf("Enter your password: ");
    checkPassword(password);
  }
  return 0;
}