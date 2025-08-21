//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void extract_metadata(char *filename)
{
  FILE *fp;
  char line[256];
  char *metadata = NULL;
  int metadata_size = 0;

  fp = fopen(filename, "r");
  if (fp == NULL)
  {
    return;
  }

  // Search for lines that start with "Metadata:"
  while (fgets(line, 256, fp) != NULL)
  {
    if (strstr(line, "Metadata:") != NULL)
    {
      // Extract the metadata line
      char *meta_start = strstr(line, ":") + 1;
      char *meta_end = strstr(meta_start, "\n");

      // Allocate memory for the metadata
      if (metadata == NULL)
      {
        metadata = malloc(metadata_size);
      }

      // Append the metadata to the buffer
      memcpy(metadata, meta_start, meta_end - meta_start);
      metadata_size += meta_end - meta_start;
    }
  }

  fclose(fp);

  // Print the extracted metadata
  if (metadata_size > 0)
  {
    printf("Metadata:\n");
    printf("%s", metadata);
  }
}

int main()
{
  extract_metadata("example.txt");
  return 0;
}