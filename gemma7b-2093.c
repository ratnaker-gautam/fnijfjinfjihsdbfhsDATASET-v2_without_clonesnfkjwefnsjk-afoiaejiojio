//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

#define MAX_WORDS 1000

int main()
{
  setlocale(LC_ALL, "");

  char text[MAX_WORDS];
  printf("Enter text: ");
  fgets(text, MAX_WORDS, stdin);

  char words[MAX_WORDS][MAX_WORDS];
  int num_words = tokenize(text, words);

  int sentiment_score = calculate_sentiment(words, num_words);

  printf("Sentiment score: %d\n", sentiment_score);

  return 0;
}

int tokenize(char *text, char ***words)
{
  int num_words = 0;
  char *ptr = text;
  char word[MAX_WORDS];

  while (ptr)
  {
    word[0] = '\0';
    ptr = strtok(ptr, " \t\n\r");
    if (ptr)
    {
      strcpy(word, ptr);
      words[num_words++] = word;
    }
  }

  return num_words;
}

int calculate_sentiment(char **words, int num_words)
{
  int sentiment_score = 0;
  for (int i = 0; i < num_words; i++)
  {
    if (strcmp(words[i], "good") == 0)
    {
      sentiment_score++;
    }
    else if (strcmp(words[i], "bad") == 0)
    {
      sentiment_score--;
    }
  }

  return sentiment_score;
}