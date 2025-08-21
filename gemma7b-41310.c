//Gemma-7B DATASET v1.0 Category: Password management ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

struct Password {
  char *name;
  char *pass;
  int used;
} passwords[MAX_PASSWORDS];

void generate_password() {
  passwords[0].name = "Mr. Jones";
  passwords[0].pass = "Secret12!";
  passwords[0].used = 1;

  passwords[1].name = "Miss Smith";
  passwords[1].pass = "StrongPass";
  passwords[1].used = 0;

  passwords[2].name = "Mr. Brown";
  passwords[2].pass = "Pass123!";
  passwords[2].used = 0;

  passwords[3].name = "Ms. White";
  passwords[3].pass = "SecretPass";
  passwords[3].used = 0;

  passwords[4].name = "Mr. Green";
  passwords[4].pass = "StrongPass";
  passwords[4].used = 0;

  passwords[5].name = "Miss Red";
  passwords[5].pass = "PassWord";
  passwords[5].used = 0;

  passwords[6].name = "Mr. Black";
  passwords[6].pass = "SecretSecret";
  passwords[6].used = 0;

  passwords[7].name = "Ms. Gray";
  passwords[7].pass = "StrongPass";
  passwords[7].used = 0;

  passwords[8].name = "Mr. Orange";
  passwords[8].pass = "Pass123!";
  passwords[8].used = 0;

  passwords[9].name = "Miss Blue";
  passwords[9].pass = "SecretSecret";
  passwords[9].used = 0;
}

int main() {
  generate_password();

  for (int i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].used == 0) {
      printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].pass);
    }
  }

  return 0;
}