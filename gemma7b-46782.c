//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: systematic
#include <stdio.h>
#include <string.h>

void beautify_html(char *html_code)
{
  int i = 0, j = 0, found = 0, indent = 0;
  char line[255], tag[255], prev_tag[255];

  for (i = 0; html_code[i] != '\0'; i++)
  {
    if (html_code[i] == '<')
    {
      found = 1;
      tag[j] = html_code[i];
      j++;
      prev_tag[j] = '\0';
      if (prev_tag[j - 1] == '>' && indent > 0)
      {
        for (int k = 0; k < indent; k++)
        {
          printf(" ");
        }
      }
    }
    else if (found)
    {
      line[i - j] = html_code[i];
      if (line[i - j] == '>' && prev_tag[j - 1] != ' ')
      {
        printf("\n");
        indent++;
      }
    }
    else
    {
      line[i] = html_code[i];
    }
  }

  printf("\n");
  for (i = 0; line[i] != '\0'; i++)
  {
    printf("%c", line[i]);
  }
}

int main()
{
  char html_code[] = "<p>This is a <b>bold</b> text.</p><br><div>This is a div tag with <strong>nested tags</strong>.</div>";

  beautify_html(html_code);

  return 0;
}