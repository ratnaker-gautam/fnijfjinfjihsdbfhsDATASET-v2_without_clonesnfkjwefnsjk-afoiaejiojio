//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
  char str[1000];
  printf("Enter a message: ");
  fgets(str, 1000, stdin);

  int sentiment = sentiment_analysis(str);

  switch (sentiment)
  {
    case 0:
      printf("Neutral\n");
      break;
    case 1:
      printf("Positive\n");
      break;
    case -1:
      printf("Negative\n");
      break;
  }

  return 0;
}

int sentiment_analysis(char *str)
{
  int positive_words = count_positive_words(str);
  int negative_words = count_negative_words(str);

  if (positive_words > negative_words)
  {
    return 1;
  }
  else if (negative_words > positive_words)
  {
    return -1;
  }
  else
  {
    return 0;
  }
}

int count_positive_words(char *str)
{
  char *words[] = {"happy", "joy", "love", "good", "excellent", "marvelous"};
  int i = 0;
  int count = 0;

  for (i = 0; i < 6; i++)
  {
    if (strstr(str, words[i]) != NULL)
    {
      count++;
    }
  }

  return count;
}

int count_negative_words(char *str)
{
  char *words[] = {"sad", "sadness", "hate", "terrible", "awful", "despicable"};
  int i = 0;
  int count = 0;

  for (i = 0; i < 6; i++)
  {
    if (strstr(str, words[i]) != NULL)
    {
      count++;
    }
  }

  return count;
}