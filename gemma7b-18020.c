//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void extract_metadata(char *filename)
{
  FILE *fp = fopen(filename, "r");
  if (fp == NULL)
  {
    return;
  }

  char buffer[MAX_BUFFER_SIZE];
  int read_bytes = fread(buffer, 1, MAX_BUFFER_SIZE, fp);
  fclose(fp);

  char *metadata_start = strstr(buffer, "Metadata:");
  if (metadata_start != NULL)
  {
    char *key_value_pairs = strstr(metadata_start, "Key-Value Pairs:");
    if (key_value_pairs != NULL)
    {
      key_value_pairs = strstr(key_value_pairs, ":");
      char *key_value_pairs_end = strstr(key_value_pairs, "End");

      char **keys = malloc(sizeof(char *) * 10);
      char **values = malloc(sizeof(char *) * 10);

      int i = 0;
      while (key_value_pairs && key_value_pairs_end && key_value_pairs[i] != '\0')
      {
        keys[i] = strndup(key_value_pairs, strchr(key_value_pairs, ":") - key_value_pairs);
        values[i] = strndup(strchr(key_value_pairs, ":") + 1, key_value_pairs_end - strchr(key_value_pairs, ":") - 1);
        i++;
      }

      printf("Extracted metadata:\n");
      for (int i = 0; keys[i] != NULL && values[i] != NULL; i++)
      {
        printf("%s: %s\n", keys[i], values[i]);
      }

      free(keys);
      free(values);
    }
  }
}

int main()
{
  extract_metadata("my_file.txt");
  return 0;
}