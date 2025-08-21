//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASS_LEN 255

int main()
{
  char pass[MAX_PASS_LEN];
  int i, strength = 0, min_length = 8, max_length = 16;

  printf("Enter password: ");
  fgets(pass, MAX_PASS_LEN, stdin);

  // Length check
  if (strlen(pass) < min_length || strlen(pass) > max_length)
  {
    printf("Password must be between %d and %d characters long.\n", min_length, max_length);
    return 1;
  }

  // Character diversity
  for (i = 0; i < strlen(pass); i++)
  {
    if (isupper(pass[i]))
      strength++;
    else if (islower(pass[i]))
      strength++;
    else if (isdigit(pass[i]))
      strength++;
  }

  // Symbol presence
  if (strchr(pass, '$') || strchr(pass, '%') || strchr(pass, '^') || strchr(pass, '&') || strchr(pass, '*'))
    strength++;

  // Strength output
  switch (strength)
  {
    case 0:
      printf("Password strength: Weak\n");
      break;
    case 1:
      printf("Password strength: Moderate\n");
      break;
    case 2:
      printf("Password strength: Strong\n");
      break;
    case 3:
      printf("Password strength: Excellent\n");
      break;
  }

  return 0;
}