//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000

int main()
{
  char text[MAX_WORDS];
  printf("Enter text: ");
  fgets(text, MAX_WORDS, stdin);

  char *words[MAX_WORDS];
  int numWords = tokenize(text, words);

  int wordFreq[MAX_WORDS];
  for (int i = 0; i < numWords; i++)
  {
    wordFreq[i] = 1;
    for (int j = i + 1; j < numWords && words[i] == words[j]; j++)
    {
      wordFreq[i]++;
    }
  }

  printf("Word frequencies:\n");
  for (int i = 0; i < numWords; i++)
  {
    printf("%s: %d\n", words[i], wordFreq[i]);
  }

  return 0;
}

int tokenize(char *text, char **words)
{
  char *ptr = text;
  int numWords = 0;
  while (ptr)
  {
    char *word = strchr(ptr, ' ') ? strchr(ptr, ' ') : ptr;
    if (word)
    {
      words[numWords++] = strdup(word);
      ptr = word + 1;
    }
    else
    {
      words[numWords++] = strdup(ptr);
      ptr = NULL;
    }
  }
  return numWords;
}