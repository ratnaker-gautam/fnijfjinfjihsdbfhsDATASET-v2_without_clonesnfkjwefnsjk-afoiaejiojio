//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

int sentiment_analysis(char *sentence)
{
  int i, positive = 0, negative = 0, neutral = 0;
  char *words[] = {"good", "excellent", "great", "wonderful", "bad", "poor", "terrible", "awful", "weak", "sad"};

  for (i = 0; i < MAX; i++)
  {
    if (sentence[i] == '\0')
      break;

    for (int j = 0; j < 10; j++)
    {
      if (strcmp(words[j], sentence + i) == 0)
      {
        if (words[j] == "good" || words[j] == "excellent" || words[j] == "great" || words[j] == "wonderful")
          positive++;
        else
          negative++;
      }
    }
  }

  if (positive > negative)
  {
    return 1;
  }
  else if (negative > positive)
  {
    return -1;
  }
  else
  {
    return 0;
  }
}

int main()
{
  char sentence[MAX] = "The movie was excellent and the acting was superb.";
  int sentiment = sentiment_analysis(sentence);

  if (sentiment == 1)
  {
    printf("The sentiment of the sentence is positive.\n");
  }
  else if (sentiment == -1)
  {
    printf("The sentiment of the sentence is negative.\n");
  }
  else
  {
    printf("The sentiment of the sentence is neutral.\n");
  }

  return 0;
}