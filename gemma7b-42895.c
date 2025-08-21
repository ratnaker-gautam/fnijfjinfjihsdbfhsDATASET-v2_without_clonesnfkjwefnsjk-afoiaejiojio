//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: asynchronous
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Beautifier {
  char buffer[MAX_BUFFER_SIZE];
  int position;
  int line_number;
} Beautifier;

void beautify_html(Beautifier *beautifier, char *html_code) {
  int i = 0;
  char previous_character = '\0';
  beautifier->position = 0;
  beautifier->line_number = 1;

  for (i = 0; html_code[i] != '\0'; i++) {
    switch (html_code[i]) {
      case '<':
        beautifier->buffer[beautifier->position++] = '\n';
        beautifier->buffer[beautifier->position++] = ' ';
        beautifier->line_number++;
        break;
      case ' ':
        if (previous_character == '<') {
          beautifier->buffer[beautifier->position++] = ' ';
        } else if (beautifier->position > 0 && beautifier->buffer[beautifier->position - 1] != '\n') {
          beautifier->buffer[beautifier->position++] = ' ';
        }
        break;
      default:
        beautifier->buffer[beautifier->position++] = html_code[i];
    }

    previous_character = html_code[i];
  }

  beautifier->buffer[beautifier->position] = '\0';
}

int main() {
  Beautifier beautifier;
  char html_code[] = "<p>This is a sample HTML code.</p>\n";

  beautify_html(&beautifier, html_code);

  printf("%s\n", beautifier.buffer);

  return 0;
}