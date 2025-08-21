//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

void beautify_html(char *html_code)
{
  char *buffer = malloc(MAX_BUFFER_SIZE);
  int buffer_size = MAX_BUFFER_SIZE;

  // Indent all tags
  int i = 0;
  for (i = 0; html_code[i] != '\0'; i++)
  {
    if (html_code[i] == '<' && html_code[i + 1] != '/')
    {
      int start_pos = i;
      for (int j = i + 1; html_code[j] != '>'; j++)
      {
        if (html_code[j] == ' ')
        {
          buffer = realloc(buffer, buffer_size * 2);
          buffer_size *= 2;
          memcpy(buffer, html_code, start_pos);
          buffer[start_pos] = '\t';
          memcpy(buffer + start_pos + 1, html_code + start_pos, j - start_pos);
          i = j - 1;
          break;
        }
      }
    }
  }

  // Replace all double quotes with single quotes
  for (i = 0; html_code[i] != '\0'; i++)
  {
    if (html_code[i] == '"')
    {
      html_code[i] = '\'';
    }
  }

  // Free the buffer
  free(buffer);
}

int main()
{
  char *html_code = "<h1>Hello, world!</h1>\n"
    "<p>This is a paragraph of text.</p>\n"
    "<div>This is a div tag.</div>";

  beautify_html(html_code);

  printf("%s", html_code);

  return 0;
}