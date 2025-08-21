//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: curious
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512

typedef struct {
  char *input;
  int input_length;
  int input_index;
  char *output;
  int output_length;
  int output_index;
} HTMLBeautifier;

HTMLBeautifier *HTMLBeautifier_new(char *input, int input_length) {
  HTMLBeautifier *beautifier = malloc(sizeof(HTMLBeautifier));
  beautifier->input = input;
  beautifier->input_length = input_length;
  beautifier->input_index = 0;
  beautifier->output = malloc(sizeof(char) * MAX_LINE_LENGTH);
  beautifier->output_length = 0;
  beautifier->output_index = 0;
  return beautifier;
}

void HTMLBeautifier_free(HTMLBeautifier *beautifier) {
  free(beautifier->input);
  free(beautifier->output);
  free(beautifier);
}

void HTMLBeautifier_indent(HTMLBeautifier *beautifier) {
  for (int i = 0; i < beautifier->output_index; i++) {
    beautifier->output[i] = ' ';
  }
  beautifier->output_index = 0;
}

void HTMLBeautifier_write(HTMLBeautifier *beautifier, char *string) {
  int length = strlen(string);
  for (int i = 0; i < length; i++) {
    beautifier->output[beautifier->output_index++] = string[i];
  }
}

void HTMLBeautifier_write_line(HTMLBeautifier *beautifier, char *string) {
  HTMLBeautifier_write(beautifier, string);
  HTMLBeautifier_write(beautifier, "\n");
}

void HTMLBeautifier_beautify(HTMLBeautifier *beautifier) {
  while (beautifier->input_index < beautifier->input_length) {
    char c = beautifier->input[beautifier->input_index++];
    switch (c) {
      case '<':
        HTMLBeautifier_write(beautifier, "<");
        if (beautifier->input[beautifier->input_index] == '/') {
          beautifier->input_index++;
          HTMLBeautifier_write(beautifier, "/");
        }
        while (beautifier->input_index < beautifier->input_length) {
          c = beautifier->input[beautifier->input_index++];
          if (c == '>') {
            HTMLBeautifier_write(beautifier, ">");
            break;
          } else {
            HTMLBeautifier_write(beautifier, &c);
          }
        }
        HTMLBeautifier_write_line(beautifier, "");
        HTMLBeautifier_indent(beautifier);
        break;
      case '>':
        HTMLBeautifier_write(beautifier, ">");
        HTMLBeautifier_write_line(beautifier, "");
        HTMLBeautifier_indent(beautifier);
        break;
      default:
        HTMLBeautifier_write(beautifier, &c);
        break;
    }
  }
}

int main() {
  char *input = "<html>\n<head>\n<title>Hello World</title>\n</head>\n<body>\n<h1>Hello World</h1>\n</body>\n</html>";
  int input_length = strlen(input);
  HTMLBeautifier *beautifier = HTMLBeautifier_new(input, input_length);
  HTMLBeautifier_beautify(beautifier);
  printf("%s", beautifier->output);
  HTMLBeautifier_free(beautifier);
  return 0;
}