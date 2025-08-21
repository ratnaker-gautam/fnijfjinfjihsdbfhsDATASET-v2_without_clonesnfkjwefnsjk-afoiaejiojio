//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINES 1000
#define MAX_TOKENS 100

typedef struct {
  char *tokens[MAX_TOKENS];
  int num_tokens;
} Line;

Line lines[MAX_LINES];
int num_lines;

void read_data(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    // Tokenize the line.
    char *tokens[MAX_TOKENS];
    int num_tokens = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
      tokens[num_tokens++] = token;
      token = strtok(NULL, " ");
    }

    // Add the line to the array of lines.
    Line line;
    line.num_tokens = num_tokens;
    memcpy(line.tokens, tokens, num_tokens * sizeof(char *));
    lines[num_lines++] = line;
  }

  fclose(fp);
}

void print_data() {
  for (int i = 0; i < num_lines; i++) {
    Line line = lines[i];
    for (int j = 0; j < line.num_tokens; j++) {
      printf("%s ", line.tokens[j]);
    }
    printf("\n");
  }
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  read_data(argv[1]);
  print_data();

  return 0;
}