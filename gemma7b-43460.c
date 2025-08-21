//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSWORD_MINIMUM_LENGTH 8

int main()
{
  char password[PASSWORD_MINIMUM_LENGTH];
  int password_length = 0;

  printf("Enter a password: ");
  fgets(password, PASSWORD_MINIMUM_LENGTH, stdin);

  password_length = strlen(password);

  if (password_length < PASSWORD_MINIMUM_LENGTH)
  {
    printf("Password too short. Minimum %d characters required.\n", PASSWORD_MINIMUM_LENGTH);
  }
  else if (has_upper_case(password) && has_lower_case(password) && has_number(password))
  {
    printf("Strong password.\n");
  }
  else
  {
    printf("Password is weak. Please use a stronger password.\n");
  }

  return 0;
}

int has_upper_case(char *password)
{
  for (int i = 0; password[i] != '\0'; i++)
  {
    if (password[i] >= 'A' && password[i] <= 'Z')
    {
      return 1;
    }
  }

  return 0;
}

int has_lower_case(char *password)
{
  for (int i = 0; password[i] != '\0'; i++)
  {
    if (password[i] >= 'a' && password[i] <= 'z')
    {
      return 1;
    }
  }

  return 0;
}

int has_number(char *password)
{
  for (int i = 0; password[i] != '\0'; i++)
  {
    if (password[i] >= '0' && password[i] <= '9')
    {
      return 1;
    }
  }

  return 0;
}