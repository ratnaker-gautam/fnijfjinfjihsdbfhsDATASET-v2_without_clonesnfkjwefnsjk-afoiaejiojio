//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1000
#define MAX_TOKENS 100

char *tokenize(char *line);
int is_keyword(char *token);

int main() {
  FILE *fp;
  char line[MAX_LINE];
  char *tokens[MAX_TOKENS];
  int num_tokens;
  char *filename = "resume.txt";

  fp = fopen(filename, "r");
  if (fp == NULL) {
    printf("Error: Could not open file %s\n", filename);
    exit(1);
  }

  while (fgets(line, MAX_LINE, fp)!= NULL) {
    num_tokens = 0;
    tokens[num_tokens] = tokenize(line);
    while (tokens[num_tokens]!= NULL) {
      if (is_keyword(tokens[num_tokens])) {
        printf("%s\n", tokens[num_tokens]);
      }
      num_tokens++;
      tokens[num_tokens] = tokenize(NULL);
    }
  }

  fclose(fp);
  return 0;
}

char *tokenize(char *line) {
  char *token = strtok(line, " ");
  while (token!= NULL) {
    token = strtok(NULL, " ");
  }
  return token;
}

int is_keyword(char *token) {
  if (strcmp(token, "programming") == 0 ||
      strcmp(token, "java") == 0 ||
      strcmp(token, "c++") == 0 ||
      strcmp(token, "python") == 0 ||
      strcmp(token, "web") == 0 ||
      strcmp(token, "development") == 0) {
    return 1;
  } else {
    return 0;
  }
}