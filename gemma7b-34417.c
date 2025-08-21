//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void beautify_html(char **buffer)
{
  int i, j, k, indent = 0;
  char *p, *q, line[MAX_BUFFER_SIZE];

  for (i = 0; buffer[i] != NULL; i++)
  {
    p = buffer[i];
    strcpy(line, p);

    // Indent lines that are after a closing tag
    if (line[0] == '}' && indent > 0)
    {
      for (j = 0; line[j] != '\0'; j++)
      {
        line[j] = ' ';
      }
      indent--;
    }

    // Add indents for lines that are after an opening tag
    if (line[0] == '<' && line[1] != '/')
    {
      indent++;
    }

    // Replace all consecutive whitespace with a single space
    for (k = 0; line[k] != '\0'; k++)
    {
      if (line[k] == ' ' && line[k-1] == ' ')
      {
        line[k] = ' ';
      }
    }

    // Print the line
    printf("%s\n", line);
  }
}

int main()
{
  char *buffer[] = {"<h4>Hello, world!</h4>", "<p>This is a paragraph.</p>", "</h4>", "<p>Another paragraph.</p>", "<div>This is a div.</div>"};

  beautify_html(buffer);

  return 0;
}