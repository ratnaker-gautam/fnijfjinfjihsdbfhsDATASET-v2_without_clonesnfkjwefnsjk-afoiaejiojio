//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s filename\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  char line[MAX_LINE_LEN];
  while (fgets(line, MAX_LINE_LEN, fp) != NULL) {
    // Remove any leading or trailing whitespace
    size_t len = strlen(line);
    while (len > 0 && isspace(line[len - 1])) {
      len--;
    }
    line[len] = '\0';

    // Convert the line to lowercase
    for (size_t i = 0; i < len; i++) {
      line[i] = tolower(line[i]);
    }

    // Replace certain keywords with post-apocalyptic equivalents
    char *keywords[] = {"the", "of", "and", "a", "in", "to", "on", "for", "is", "are"};
    char *replacements[] = {"da", "uv", "&", "an", "inta", "ta", "on", "fer", "is", "ar"};
    for (size_t i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
      char *start = strstr(line, keywords[i]);
      while (start != NULL) {
        size_t keyword_len = strlen(keywords[i]);
        memcpy(start, replacements[i], keyword_len);
        start = strstr(start + keyword_len, keywords[i]);
      }
    }

    // Print the modified line
    printf("%s\n", line);
  }

  fclose(fp);

  return EXIT_SUCCESS;
}