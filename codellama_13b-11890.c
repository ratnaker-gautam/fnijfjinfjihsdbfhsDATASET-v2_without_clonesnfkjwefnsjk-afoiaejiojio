//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: rigorous
// HTMLBeautifier.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define INDENT_SIZE 4

void indent(int level) {
  for (int i = 0; i < level; i++) {
    printf(" ");
  }
}

void print_tag(const char *tag, bool is_open) {
  if (is_open) {
    printf("<%s>\n", tag);
  } else {
    printf("</%s>\n", tag);
  }
}

void print_attributes(const char *attributes) {
  char *attribute = strtok(attributes, " ");
  while (attribute != NULL) {
    printf(" %s", attribute);
    attribute = strtok(NULL, " ");
  }
}

void print_text(const char *text) {
  printf("%s\n", text);
}

void print_html(const char *html) {
  char *token = strtok(html, " ");
  while (token != NULL) {
    if (token[0] == '<') {
      if (token[1] == '/') {
        print_tag(token + 2, false);
      } else {
        print_tag(token + 1, true);
      }
    } else {
      print_text(token);
    }
    token = strtok(NULL, " ");
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <html_file>\n", argv[0]);
    return 1;
  }

  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error opening file %s\n", argv[1]);
    return 1;
  }

  char html[1024];
  while (fgets(html, sizeof(html), file)) {
    print_html(html);
  }

  fclose(file);
  return 0;
}