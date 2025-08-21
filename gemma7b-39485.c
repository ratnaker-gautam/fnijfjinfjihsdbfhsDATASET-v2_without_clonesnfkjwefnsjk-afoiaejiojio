//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: energetic
#include <stdio.h>
#include <string.h>

void beautify_html(char *html)
{
  char *p = html;
  char *nl = "\n";
  char *sp = " ";

  while (*p)
  {
    switch (*p)
    {
      case '<':
        *p++ = '<';
        *p++ = ' ';
        break;
      case '>':
        *p++ = '>';
        *p++ = ' ';
        break;
      case '=':
        *p++ = '=';
        *p++ = ' ';
        break;
      case '/':
        *p++ = '/';
        *p++ = ' ';
        break;
      case ' ':
        if (*(p-1) == '<' || *(p-1) == '>' || *(p-1) == '=' || *(p-1) == '/')
          *p = nl;
        else
          *p = sp;
        break;
      default:
        p++;
    }
  }

  *p = '\0';

  return;
}

int main()
{
  char html[] = "<p>This is a <b>bold</b> sentence.</p>\n";

  beautify_html(html);

  printf("%s", html);

  return 0;
}