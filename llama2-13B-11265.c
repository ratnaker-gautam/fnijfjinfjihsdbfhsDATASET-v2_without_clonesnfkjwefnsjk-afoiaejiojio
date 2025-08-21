//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: protected
#define MAX_LINE_LENGTH 80
#define MAX_INDENT 4

void html_beautify(char* input) {
  char* output = malloc(strlen(input) * 2);
  char* cursor = output;
  char* line = input;
  int line_length = strcspn(line, "\n ");
  int indent = 0;

  while (*line != '\0') {
    if (*line == '<') {
      // Found an opening tag, let's check if it's self-closing
      if (*(line + 1) == '/') {
        // Self-closing tag, just copy the tag and move on
        memcpy(cursor, line, 2);
        cursor += 2;
        line += 2;
      } else {
        // Not self-closing, so let's calculate the indent and copy the tag
        int tag_length = strcspn(line, "> ");
        memcpy(cursor, line, tag_length);
        cursor += tag_length;
        line += tag_length;
        indent += tag_length;
      }
    } else if (*line == '>') {
      // Found a closing tag, let's decrement the indent
      indent -= line_length;
      if (indent < 0) {
        indent = 0;
      }
    } else if (*line == ' ') {
      // Found a space, let's increment the indent
      indent += line_length;
      if (indent > MAX_INDENT) {
        indent = MAX_INDENT;
      }
    }
    line_length = strcspn(line, "\n ");
  }

  // Copy the remaining text and update the cursor position
  memcpy(cursor, line, strlen(line));
  cursor += strlen(line);

  // Add a newline character at the end of the output
  *(cursor++) = '\n';
  *(cursor++) = '\0';

  // Free the memory allocated for the output
  free(output);
}

int main() {
  char input[] = "<html><body>Hello world!</body></html>";
  html_beautify(input);
  return 0;
}