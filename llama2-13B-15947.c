//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: authentic
// chtml_beautifier.c

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 4

void html_beautify(char *input) {
  char *line, *token, *next_token;
  int i, j, indent = 0;
  char *output = malloc(strlen(input) * 2);

  // Tokenize the input HTML
  for (i = 0; input[i]; i++) {
    if (isspace(input[i])) {
      continue;
    }
    token = &input[i];
    while ((j = strcspn(token, " \t\r\n")) != 0) {
      output[indent + j] = *token;
      token += j;
    }
    output[indent + strlen(token) - 1] = '\0';
    indent += strlen(token) - 1;
    if (*token == '<') {
      // Start of a tag
      next_token = strchr(token, '>');
      if (next_token) {
        *next_token = '\0';
        // Remove any leading whitespace
        while (isspace(token[0])) {
          token++;
        }
        // Remove any trailing whitespace
        while (isspace(next_token[strcspn(next_token, " \t\r\n") - 1])) {
          next_token[strcspn(next_token, " \t\r\n") - 1] = '\0';
        }
        // Output the tag name and attributes
        printf(" %s%s%s", indent > MAX_INDENT ? "\n" : "", token, next_token + 1);
        indent = 0;
      }
    } else if (*token == '>') {
      // End of a tag
      printf("\n");
      indent = 0;
    } else {
      // Text or comment
      output[indent] = *token;
      indent++;
    }
  }
  // Output any remaining text or comments
  if (indent > 0) {
    printf("%s\n", output);
  }
  free(output);
}

int main(void) {
  char input[] = "<html><body><p>This is a<b> beautiful</b> paragraph.</p><p>With<i> emphasis</i> and <u>underlines</u>.</p></body></html>";
  html_beautify(input);
  return 0;
}