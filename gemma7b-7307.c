//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void morph_resume(char **resume, int size)
{
  int i, j, k, l, count = 0, parsed_size = 0;
  char **parsed_resume = NULL;
  char temp_buffer[1024];

  for (i = 0; i < size; i++)
  {
    for (j = 0; resume[i][j] != '\0'; j++)
    {
      if (resume[i][j] >= 'a' && resume[i][j] <= 'z')
      {
        count++;
      }
    }
  }

  parsed_size = count + 1;
  parsed_resume = malloc(parsed_size * sizeof(char *));

  for (k = 0; k < parsed_size; k++)
  {
    parsed_resume[k] = malloc(1024 * sizeof(char));
  }

  for (i = 0; i < size; i++)
  {
    for (j = 0; resume[i][j] != '\0'; j++)
    {
      if (resume[i][j] >= 'a' && resume[i][j] <= 'z')
      {
        l = 0;
        for (k = 0; resume[i][j] != '\0'; k++)
        {
          if (resume[i][k] >= 'a' && resume[i][k] <= 'z')
          {
            parsed_resume[l][0] = resume[i][k];
            l++;
          }
        }
      }
    }
  }

  printf("Number of words in the resume: %d\n", count);
  printf("Parsed resume:\n");
  for (i = 0; i < parsed_size; i++)
  {
    for (j = 0; parsed_resume[i][j] != '\0'; j++)
    {
      printf("%s ", parsed_resume[i][j]);
    }
    printf("\n");
  }

  free(parsed_resume);
}

int main()
{
  char *resume = "John Doe\n123 Main St.\nNew York, NY 10001\n\nObjective: To find a position where I can use my skills and experience to make a positive impact.\n\nSkills:\n- Programming Languages: C++, Java, Python\n- Data Structures: Trees, Graphs\n- Algorithms: Sorting, Searching\n";

  morph_resume(&resume, strlen(resume));

  return 0;
}