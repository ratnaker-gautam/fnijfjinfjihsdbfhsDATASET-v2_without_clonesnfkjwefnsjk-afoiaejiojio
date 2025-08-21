//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

void beautify_html(char *html_code)
{
  int i = 0, line_number = 1, indent_level = 0;
  char current_tag[255] = "";

  for (i = 0; html_code[i] != '\0'; i++)
  {
    if (html_code[i] == '<')
    {
      strcpy(current_tag, &html_code[i + 1]);
      if (current_tag[0] == 'h')
      {
        indent_level++;
      }
    }
    else if (html_code[i] == '>')
    {
      if (current_tag[0] == 'h')
      {
        indent_level--;
      }
    }
    else
    {
      switch (line_number % 3)
      {
        case 0:
          printf("\n");
          break;
        case 1:
          printf("  ");
          break;
        case 2:
          printf("    ");
          break;
      }

      printf("%c", html_code[i]);
    }

    line_number++;
  }

  printf("\n");
}

int main()
{
  char html_code[] = "<p>Hello, world!</p><h1>Welcome to my website!</h1>";
  beautify_html(html_code);

  return 0;
}