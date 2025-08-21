//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LEN 128

int main()
{
  char password[MAX_PASSWORD_LEN];

  printf("Enter a password: ");
  fgets(password, MAX_PASSWORD_LEN, stdin);

  // Check password strength
  int strength = check_password_strength(password);

  // Print password strength
  switch (strength)
  {
    case 0:
      printf("Password is very weak.\n");
      break;
    case 1:
      printf("Password is weak.\n");
      break;
    case 2:
      printf("Password is fair.\n");
      break;
    case 3:
      printf("Password is strong.\n");
      break;
    case 4:
      printf("Password is very strong.\n");
      break;
  }

  return 0;
}

int check_password_strength(char *password)
{
  int strength = 0;
  int min_length = 8;
  int has_upper = 0;
  int has_number = 0;
  int has_symbol = 0;

  // Check password length
  if (strlen(password) >= min_length)
  {
    strength++;
  }

  // Check for uppercase letter
  for (int i = 0; i < strlen(password); i++)
  {
    if (isupper(password[i]))
    {
      has_upper = 1;
    }
  }

  // Check for number
  for (int i = 0; i < strlen(password); i++)
  {
    if (isdigit(password[i]))
    {
      has_number = 1;
    }
  }

  // Check for symbol
  for (int i = 0; i < strlen(password); i++)
  {
    if (ispunct(password[i]))
    {
      has_symbol = 1;
    }
  }

  // Add points for each criteria met
  if (has_upper)
  {
    strength++;
  }
  if (has_number)
  {
    strength++;
  }
  if (has_symbol)
  {
    strength++;
  }

  return strength;
}