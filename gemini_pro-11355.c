//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: realistic
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

static int indent_level = 0;
static int indent_size = 2;

static void print_line(const char *line) {
  for (int i = 0; i < indent_level * indent_size; i++) {
    putchar(' ');
  }
  puts(line);
}

static void parse_line(const char *line) {
  int len = strlen(line);
  int i = 0;

  while (i < len && line[i] == ' ') {
    i++;
  }

  if (i < len) {
    if (line[i] == '<') {
      indent_level++;
    } else if (line[i] == '>') {
      indent_level--;
    }
  }

  print_line(line + i);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s filename\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    parse_line(line);
  }

  fclose(file);
  return EXIT_SUCCESS;
}