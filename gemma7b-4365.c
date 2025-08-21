//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{

  char str[1000];
  printf("Enter a message: ");
  fgets(str, 1000, stdin);

  // Spam detection algorithm
  int spam_score = 0;
  if (strstr(str, "free") || strstr(str, "lottery") || strstr(str, "miracle") || strstr(str, "prize") || strstr(str, "guaranteed"))
  {
    spam_score++;
  }
  if (strlen(str) > 100)
  {
    spam_score++;
  }
  if (str[0] >= 'A' && str[0] <= 'Z')
  {
    spam_score++;
  }
  if (str[0] == '$' || str[0] == '%')
  {
    spam_score++;
  }

  // Spam score interpretation
  if (spam_score == 0)
  {
    printf("Your message is clean.\n");
  }
  else if (spam_score == 1)
  {
    printf("Your message has some suspicious elements.\n");
  }
  else if (spam_score == 2)
  {
    printf("Your message is likely spam.\n");
  }
  else
  {
    printf("Your message is definitely spam.\n");
  }

  return 0;
}