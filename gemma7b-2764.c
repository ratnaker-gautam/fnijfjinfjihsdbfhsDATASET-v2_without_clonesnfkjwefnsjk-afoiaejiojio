//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWD_LEN 255

int main()
{
  char passwd[MAX_PASSWD_LEN];
  int strength = 0;

  printf("Enter a password: ");
  fgets(passwd, MAX_PASSWD_LEN, stdin);

  // Check for minimum length
  if (strlen(passwd) < 8)
  {
    strength--;
  }

  // Check for uppercase letter
  if (!strchr(passwd, 'A'))
  {
    strength--;
  }

  // Check for lowercase letter
  if (!strchr(passwd, 'a'))
  {
    strength--;
  }

  // Check for number
  if (!strchr(passwd, '0') || !strchr(passwd, '9'))
  {
    strength--;
  }

  // Check for special character
  if (!strchr(passwd, '!'))
  {
    strength--;
  }

  // Print strength
  switch (strength)
  {
    case 5:
      printf("Strength: Strong\n");
      break;
    case 4:
      printf("Strength: Good\n");
      break;
    case 3:
      printf("Strength: Moderate\n");
      break;
    case 2:
      printf("Strength: Weak\n");
      break;
    case 1:
      printf("Strength: Very Weak\n");
      break;
  }

  return 0;
}