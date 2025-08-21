//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  char line[MAX_LINE_LENGTH];
  int line_number = 0;
  int in_tag = 0;
  int in_attribute = 0;
  int attribute_value_quoted = 0;
  int attribute_value_started = 0;

  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    line_number++;

    for (int i = 0; i < strlen(line); i++) {
      char c = line[i];

      if (c == '<') {
        if (in_tag == 0) {
          printf("%*s", line_number, "");
          printf("<");
          in_tag = 1;
        }
      } else if (c == '>') {
        if (in_tag == 1) {
          printf(">\n");
          in_tag = 0;
        }
      } else if (c == '"') {
        if (in_attribute == 1) {
          if (attribute_value_quoted == 0) {
            printf("\"");
            attribute_value_quoted = 1;
          } else if (attribute_value_started == 1) {
            printf("\"");
            attribute_value_quoted = 0;
            attribute_value_started = 0;
          }
        }
      } else if (c == '=') {
        if (in_attribute == 1 && attribute_value_started == 0) {
          printf("=");
          attribute_value_started = 1;
        }
      } else if (c == ' ' || c == '\t') {
        if (in_tag == 1) {
          printf(" ");
        }
      } else {
        printf("%c", c);
      }
    }
  }

  fclose(fp);

  return EXIT_SUCCESS;
}