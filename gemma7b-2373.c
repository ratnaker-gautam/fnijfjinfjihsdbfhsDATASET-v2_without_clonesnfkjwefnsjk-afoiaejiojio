//Gemma-7B DATASET v1.0 Category: Password management ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORDS 10

typedef struct Password {
  char name[20];
  char password[20];
} Password;

Password passwords[MAX_PASSWORDS];

int main() {
  int i = 0;
  char command[20];

  for (;;) {
    printf("Enter command (add/list/exit): ");
    scanf("%s", command);

    switch (command[0]) {
      case 'a':
        addPassword();
        break;
      case 'l':
        listPasswords();
        break;
      case 'e':
        exit(0);
        break;
      default:
        printf("Invalid command.\n");
    }
  }
}

void addPassword() {
  int i = MAX_PASSWORDS - 1;
  passwords[i].name[0] = '\0';
  passwords[i].password[0] = '\0';

  printf("Enter password name: ");
  scanf("%s", passwords[i].name);

  printf("Enter password: ");
  scanf("%s", passwords[i].password);

  passwords[i].name[0] = passwords[i].name[0] | 0x20;
  passwords[i].password[0] = passwords[i].password[0] | 0x20;
}

void listPasswords() {
  int i;
  for (i = 0; i < MAX_PASSWORDS; i++) {
    if (passwords[i].name[0] != '\0') {
      printf("%s: %s\n", passwords[i].name, passwords[i].password);
    }
  }
}