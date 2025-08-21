//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: enthusiastic
#include <stdio.h>
#include <string.h>

int sentiment_analysis(char *sentence)
{
  int positive = 0, negative = 0, neutral = 0;
  char *words[] = {"happy", "sad", "good", "bad", "excellent", "terrible"};

  for (int i = 0; i < 6; i++)
  {
    if (strstr(sentence, words[i]))
    {
      switch (i)
      {
        case 0:
          positive++;
          break;
        case 1:
          negative++;
          break;
        case 2:
          neutral++;
          break;
      }
    }
  }

  return (positive - negative) * 2 + neutral;
}

int main()
{
  char sentence[] = "I am very happy today, but I am also sad about my friend's problems.";

  int sentiment = sentiment_analysis(sentence);

  switch (sentiment)
  {
    case 0:
      printf("The sentiment of the sentence is neutral.");
      break;
    case 1:
      printf("The sentiment of the sentence is positive.");
      break;
    case -1:
      printf("The sentiment of the sentence is negative.");
      break;
  }

  return 0;
}