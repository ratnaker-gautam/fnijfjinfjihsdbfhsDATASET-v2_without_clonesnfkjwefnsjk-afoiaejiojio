//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define MAX_PASSWD_LENGTH 255

typedef struct passwd_strength_check {
  int strength;
  char message[256];
} passwd_strength_check;

passwd_strength_check check_passwd_strength(char *passwd) {
  passwd_strength_check check;
  check.strength = 0;
  check.message[0] = '\0';

  if (strlen(passwd) < 8) {
    strcat(check.message, "Password too short. ");
  } else if (strlen(passwd) > MAX_PASSWD_LENGTH) {
    strcat(check.message, "Password too long. ");
  } else if (!isalnum(passwd[0])) {
    strcat(check.message, "Password must start with an alphanumeric character. ");
  } else if (!strcmp(passwd, strcpy(passwd, passwd + 1))) {
    strcat(check.message, "Password is not strong enough. ");
  } else {
    check.strength = 3;
    strcat(check.message, "Password is strong. ");
  }

  return check;
}

int main() {
  char passwd[MAX_PASSWD_LENGTH];
  printf("Enter your password: ");
  fgets(passwd, MAX_PASSWD_LENGTH, stdin);

  passwd_strength_check check = check_passwd_strength(passwd);

  if (check.strength == 0) {
    printf("Error: %s", check.message);
  } else {
    printf("Password strength: %d\n", check.strength);
    printf("Message: %s", check.message);
  }

  return 0;
}