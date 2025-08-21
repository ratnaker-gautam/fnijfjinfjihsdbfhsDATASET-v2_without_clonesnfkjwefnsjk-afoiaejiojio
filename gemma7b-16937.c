//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1024

void beautify_html(char **lines)
{
  int i, j, k, indent = 0;
  char line[MAX_LINES], tmp[MAX_LINES];

  for (i = 0; lines[i] != NULL; i++)
  {
    strcpy(line, lines[i]);
    k = 0;
    for (j = 0; line[j] != '\0'; j++)
    {
      if (line[j] == '<' && line[j + 1] == 'h')
      {
        indent++;
      } else if (line[j] == '>' && line[j - 1] == 'h')
      {
        indent--;
      } else if (line[j] == '\n')
      {
        for (k = 0; k < indent; k++)
        {
          tmp[k] = ' ';
        }
        tmp[k] = '\n';
        lines[i] = strdup(tmp);
      }
    }
  }

  return;
}

int main()
{
  char *lines[] = {
    "<h1>The Last Hope</h1>",
    "<p>We are the remnants of a once glorious civilization.</p>",
    "<h2>Our Struggle for Survival</h2>",
    "<p>We fight for our survival against the wasteland and its dangers.</p>",
    "<h3>The Future is Bright</h3>",
    "<p>We believe that one day, we will rebuild our world.</p>",
    NULL
  };

  beautify_html(lines);

  for (int i = 0; lines[i] != NULL; i++)
  {
    printf("%s", lines[i]);
  }

  return 0;
}