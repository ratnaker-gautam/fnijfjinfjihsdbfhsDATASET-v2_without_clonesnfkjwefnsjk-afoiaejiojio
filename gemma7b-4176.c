//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
  char password[MAX_PASSWORD_LENGTH];

  printf("Enter a password: ");
  fgets(password, MAX_PASSWORD_LENGTH, stdin);

  int password_strength = check_password_strength(password);

  switch (password_strength)
  {
    case 0:
      printf("Password is too weak.\n");
      break;
    case 1:
      printf("Password is acceptable.\n");
      break;
    case 2:
      printf("Password is strong.\n");
      break;
    case 3:
      printf("Password is very strong.\n");
      break;
    default:
      printf("Error.\n");
  }

  return 0;
}

int check_password_strength(char *password)
{
  int password_length = strlen(password);
  int has_upper_case = 0;
  int has_lower_case = 0;
  int has_numbers = 0;
  int has_symbols = 0;

  for (int i = 0; i < password_length; i++)
  {
    if (isupper(password[i]))
      has_upper_case = 1;
    else if (islower(password[i]))
      has_lower_case = 1;
    else if (isdigit(password[i]))
      has_numbers = 1;
    else if (ispunct(password[i]))
      has_symbols = 1;
  }

  if (password_length < 8)
    return 0;
  else if (has_upper_case && has_lower_case && has_numbers)
    return 2;
  else if (has_upper_case || has_lower_case || has_numbers)
    return 1;
  else
    return 0;
}