//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 1000

void sentiment_analysis(char *str)
{
  int i, count = 0, positive = 0, negative = 0, neutral = 0;
  char sentiment[MAX];

  for (i = 0; str[i] != '\0'; i++)
  {
    if (str[i] >= 'a' && str[i] <= 'z')
    {
      count++;
    }

    if (str[i] == 'p' || str[i] == 'P')
    {
      positive++;
    }

    if (str[i] == 'n' || str[i] == 'N')
    {
      negative++;
    }

    if (str[i] == 'u' || str[i] == 'U')
    {
      neutral++;
    }
  }

  sentiment[0] = 'S';
  sentiment[1] = ':';
  sentiment[2] = '\0';

  if (positive > negative)
  {
    sentiment[3] = 'P';
  }
  else if (negative > positive)
  {
    sentiment[3] = 'N';
  }
  else
  {
    sentiment[3] = 'U';
  }

  printf("%s", sentiment);
}

int main()
{
  char str[] = "I am happy today. The weather is beautiful.";
  sentiment_analysis(str);

  return 0;
}