//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: calm
#include <stdio.h>
#include <string.h>

int main()
{
  char text[] = "Hello, world! C metadata extractor.";
  char metadata[1024] = "";

  // Extract metadata from text
  int i = 0;
  for (i = 0; text[i] != '\0'; i++)
  {
    if (text[i] == '{' && text[i + 1] == '}')
    {
      int start = i + 2;
      int end = text[i + 2] == '}' ? i + 2 : -1;
      char key[1024] = "";
      char value[1024] = "";

      // Extract key-value pair
      int j = 0;
      for (j = start; text[j] != '}' && text[j] != '\0'; j++)
      {
        key[j] = text[j];
      }

      key[j] = '\0';

      int k = 0;
      for (k = end; text[k] != '\0'; k++)
      {
        value[k] = text[k];
      }

      value[k] = '\0';

      // Add key-value pair to metadata
      strcat(metadata, key);
      strcat(metadata, ": ");
      strcat(metadata, value);
      strcat(metadata, "\n");
    }
  }

  // Print metadata
  printf("Metadata:\n\n");
  printf("%s", metadata);

  return 0;
}