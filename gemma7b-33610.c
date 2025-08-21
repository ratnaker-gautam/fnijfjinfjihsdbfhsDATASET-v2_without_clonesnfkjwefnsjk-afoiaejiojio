//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 1024

int main()
{
  system("/bin/clear");
  srand(time(NULL));
  char password[PASSWORD_MAX_LENGTH];
  printf("Enter your password: ");
  getline(stdin, password, PASSWORD_MAX_LENGTH);

  int password_strength = check_password_strength(password);

  switch (password_strength)
  {
    case 0:
      printf("Your password is extremely weak. Please use a stronger password.\n");
      break;
    case 1:
      printf("Your password is weak. Please use a stronger password.\n");
      break;
    case 2:
      printf("Your password is moderately strong. It may be sufficient for some purposes, but you could use a stronger password.\n");
      break;
    case 3:
      printf("Your password is strong. It should be sufficient for most purposes.\n");
      break;
    case 4:
      printf("Your password is very strong. It is highly unlikely to be cracked.\n");
      break;
  }

  return 0;
}

int check_password_strength(char *password)
{
  int password_strength = 0;
  int i = 0;

  // Check for minimum length
  if (strlen(password) < 8)
  {
    password_strength--;
  }

  // Check for uppercase letter
  for (i = 0; i < strlen(password); i++)
  {
    if (isupper(password[i]))
    {
      password_strength++;
    }
  }

  // Check for lowercase letter
  for (i = 0; i < strlen(password); i++)
  {
    if (islower(password[i]))
    {
      password_strength++;
    }
  }

  // Check for number
  for (i = 0; i < strlen(password); i++)
  {
    if (isdigit(password[i]))
    {
      password_strength++;
    }
  }

  // Check for special character
  for (i = 0; i < strlen(password); i++)
  {
    if (!isalnum(password[i]))
    {
      password_strength++;
    }
  }

  return password_strength;
}