//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: safe
#include <stdio.h>
#include <string.h>

void beautify_html(char *html_code)
{
  char *p = html_code;
  char *q = NULL;
  int indent = 0;

  while (*p)
  {
    if (*p == '<')
    {
      q = strstr(p, ">");
      int tag_length = q - p;
      int i = 0;

      for (i = 0; i < indent; i++)
      {
        printf(" ");
      }

      printf("<%s>", p);

      for (i = 0; i < tag_length; i++)
      {
        printf("%c", *p);
        p++;
      }

      printf(">\n");

      indent++;
    }
    else if (*p == '>')
    {
      indent--;
    }
    else
    {
      printf("%c", *p);
    }

    p++;
  }

  printf("\n");
}

int main()
{
  char html_code[] = "<p>This is a <b>bold</b> paragraph.</p>"
                         "<div>This is a div tag with <i>nested</i> tags.</div>";

  beautify_html(html_code);

  return 0;
}