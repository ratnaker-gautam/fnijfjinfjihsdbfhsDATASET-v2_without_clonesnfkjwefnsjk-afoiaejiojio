//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 512

int main()
{
  char buffer[MAX_BUFFER_SIZE];
  FILE *fp;
  int i, j, k, l, n, m;

  fp = fopen("text.txt", "r");
  if (fp == NULL)
  {
    return -1;
  }

  n = 0;
  while (fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL)
  {
    for (i = 0; i < MAX_BUFFER_SIZE; i++)
    {
      if (buffer[i] == '\n')
      {
        buffer[i] = '\0';
      }
    }

    m = strlen(buffer);
    for (j = 0; j < m; j++)
    {
      if (buffer[j] >= 'a' && buffer[j] <= 'z')
      {
        for (k = j; k < m && buffer[k] >= 'a' && buffer[k] <= 'z'; k++)
        {
          buffer[k] = '\0';
        }
      }
    }

    l = strlen(buffer);
    if (l > n)
    {
      n = l;
    }
  }

  fclose(fp);

  printf("The maximum length of a sentence in the text file is: %d\n", n);

  return 0;
}