//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
  char file_path[100];
  FILE* fp;
  char* p;

  printf("Enter file path: ");
  fgets(file_path, sizeof(file_path), stdin);

  fp = fopen(file_path, "r");
  if (fp == NULL)
  {
    printf("Error: Cannot open file.\n");
    exit(1);
  }

  p = NULL;
  while (1)
  {
    char line[1000];
    fgets(line, sizeof(line), fp);
    if (strcmp(line, "struct") == 0)
      break;

    char* word;
    word = strtok(line, " \n");
    while (word!= NULL)
    {
      if (strcmp(word, "struct") == 0)
      {
        printf("Error: Found'struct' in metadata.\n");
        exit(1);
      }
      if (strcmp(word, "struct") == 0)
      {
        strcpy(p, word);
      }
      word = strtok(NULL, " \n");
    }
  }

  printf("Metadata: %s\n", p);

  fclose(fp);

  return 0;
}