//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
  char *name;
  char *value;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, char *value) {
  if (num_tokens >= MAX_TOKENS) {
    printf("Error: Too many tokens\n");
    exit(1);
  }
  tokens[num_tokens].name = name;
  tokens[num_tokens].value = value;
  num_tokens++;
}

void parse_line(char *line) {
  char *key, *value;
  int i;
  for (i = 0; i < strlen(line); i++) {
    if (line[i] == ':') {
      key = strndup(line, i);
      value = strdup(line + i + 1);
      add_token(key, value);
      break;
    }
  }
}

void print_tokens() {
  int i;
  for (i = 0; i < num_tokens; i++) {
    printf("%s: %s\n", tokens[i].name, tokens[i].value);
  }
}

int main(int argc, char *argv[]) {
  FILE *fp;
  char line[MAX_TOKEN_LENGTH];
  if (argc!= 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    exit(1);
  }
  fp = fopen(argv[1], "r");
  if (fp == NULL) {
    printf("Error: Can't open file %s\n", argv[1]);
    exit(1);
  }
  while (fgets(line, MAX_TOKEN_LENGTH, fp)!= NULL) {
    parse_line(line);
  }
  fclose(fp);
  print_tokens();
  return 0;
}