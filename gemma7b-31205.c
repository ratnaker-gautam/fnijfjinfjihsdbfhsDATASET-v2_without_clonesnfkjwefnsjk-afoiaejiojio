//Gemma-7B DATASET v1.0 Category: Password management ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_PASSWORDS 10

typedef struct Password {
  char *name;
  char *pass;
  struct Password *next;
} Password;

int main()
{
  Password *passwords = NULL;
  char command[20];

  while (1)
  {
    printf("Enter command (add/list/del/exit): ");
    scanf("%s", command);

    switch (command[0])
    {
      case 'a':
        add_password(&passwords);
        break;
      case 'l':
        list_passwords(passwords);
        break;
      case 'd':
        delete_password(&passwords);
        break;
      case 'e':
        exit(0);
    }
  }

  return 0;
}

void add_password(Password **passwords)
{
  Password *new_password = malloc(sizeof(Password));
  new_password->name = malloc(20);
  new_password->pass = malloc(20);
  new_password->next = NULL;

  printf("Enter password name: ");
  scanf("%s", new_password->name);

  printf("Enter password: ");
  scanf("%s", new_password->pass);

  if (*passwords == NULL)
  {
    *passwords = new_password;
  }
  else
  {
    (*passwords)->next = new_password;
  }
}

void list_passwords(Password *passwords)
{
  while (passwords)
  {
    printf("Name: %s, Password: %s\n", passwords->name, passwords->pass);
    passwords = passwords->next;
  }
}

void delete_password(Password **passwords)
{
  char name[20];

  printf("Enter password name: ");
  scanf("%s", name);

  Password *prev = NULL;
  Password *curr = *passwords;

  while (curr)
  {
    if (strcmp(curr->name, name) == 0)
    {
      if (prev)
      {
        prev->next = curr->next;
      }
      else
      {
        *passwords = curr->next;
      }
      free(curr->name);
      free(curr->pass);
      free(curr);
      return;
    }
    prev = curr;
    curr = curr->next;
  }

  printf("Password not found.\n");
}