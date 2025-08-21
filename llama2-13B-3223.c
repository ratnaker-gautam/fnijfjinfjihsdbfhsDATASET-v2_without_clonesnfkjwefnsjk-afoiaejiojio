//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024
#define INDENT 4

void html_beautify(char* input) {
  char* output = malloc(strlen(input) * 2);
  char* current = output;
  char* last_tag = NULL;
  char* last_close = NULL;
  char* current_tag = NULL;
  char* current_attr = NULL;

  // tokenize the input HTML
  for (char* p = input; *p; p++) {
    if (*p == '<') {
      // start of tag
      current_tag = p;
      last_tag = NULL;
      last_close = NULL;
      current = current_tag;
    } else if (*p == '>') {
      // end of tag
      if (last_tag != NULL) {
        // close previous tag
        if (last_close == NULL) {
          last_close = current_tag;
        }
        *last_close = '\0';
        last_close = NULL;
      }
      last_tag = NULL;
      current = current_tag;
    } else if (*p == ' ' || *p == '\t') {
      // ignore whitespace
    } else if (*p == '/') {
      // start of self-closing tag
      current_tag = p;
      last_tag = NULL;
      last_close = NULL;
      current = current_tag;
    } else if (*p == '!' && p[1] == '[' && p[2] == ']') {
      // ignore comments
    } else {
      // assume it's an attribute name
      current_attr = p;
    }
  }

  // now, let's beautify the HTML
  for (char* p = output; *p; p++) {
    if (last_tag != NULL) {
      // close previous tag
      if (last_close == NULL) {
        last_close = p;
      }
      *last_close = '\0';
      last_close = NULL;
    }
    // handle self-closing tags
    if (current_tag != NULL && current_tag[1] == ']') {
      // remove self-closing tag
      *p = '\0';
      p = current_tag;
      current_tag = NULL;
    }
    // handle attributes
    if (current_attr != NULL) {
      // remove whitespace around attributes
      char* attr_start = p;
      char* attr_end = p;
      while (*attr_end && *attr_end != ' ') {
        attr_end++;
      }
      *attr_end = '\0';
      attr_end = NULL;
      p = attr_start;
      current_attr = NULL;
    }
    // handle indentation
    if (p > output && *(p - 1) == '>') {
      // increase indentation for opening tags
      for (int i = 0; i < INDENT; i++) {
        *p++ = ' ';
      }
    }
    // handle closing tags
    if (last_tag != NULL) {
      // close previous tag
      *last_close = '\0';
      last_close = NULL;
      last_tag = NULL;
    }
  }

  // done!
  printf("%s\n", output);
}

int main() {
  char input[] = "<html><body>This is a <b>test</b> of the beautifier.</body></html>";
  html_beautify(input);
  return 0;
}