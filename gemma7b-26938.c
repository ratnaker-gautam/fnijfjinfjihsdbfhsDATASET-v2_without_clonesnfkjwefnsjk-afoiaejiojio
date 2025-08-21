//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: recursive
#include <stdio.h>
#include <string.h>

int passwordStrength(char *password)
{
  int strength = 0;
  char lowercase = 0, uppercase = 0, number = 0, symbol = 0;
  int i = 0;

  for (i = 0; password[i] != '\0'; i++)
  {
    if (password[i] >= 'a' && password[i] <= 'z')
      lowercase = 1;
    else if (password[i] >= 'A' && password[i] <= 'Z')
      uppercase = 1;
    else if (password[i] >= '0' && password[i] <= '9')
      number = 1;
    else if (password[i] >= '!' && password[i] <= '@')
      symbol = 1;
  }

  if (lowercase && uppercase && number && symbol)
    strength = 5;
  else if (lowercase || uppercase || number || symbol)
    strength = 3;
  else
    strength = 1;

  return strength;
}

int main()
{
  char password[20] = "StrongPassword!";
  int strength = passwordStrength(password);

  switch (strength)
  {
    case 5:
      printf("Password: %s, Strength: Very Strong\n", password);
      break;
    case 3:
      printf("Password: %s, Strength: Strong\n", password);
      break;
    case 1:
      printf("Password: %s, Strength: Weak\n", password);
      break;
  }

  return 0;
}