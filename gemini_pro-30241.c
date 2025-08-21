//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_TOKENS 100

struct csv_reader {
  FILE *fp;
  char line[MAX_LINE_LEN];
  char *tokens[MAX_TOKENS];
  int ntokens;
};

struct csv_reader *csv_open(const char *filename) {
  struct csv_reader *r = malloc(sizeof(struct csv_reader));
  if (!r) return NULL;

  r->fp = fopen(filename, "r");
  if (!r->fp) {
    free(r);
    return NULL;
  }

  r->line[0] = '\0';
  r->ntokens = 0;
  for (int i = 0; i < MAX_TOKENS; i++) {
    r->tokens[i] = NULL;
  }

  return r;
}

void csv_close(struct csv_reader *r) {
  if (r) {
    if (r->fp) fclose(r->fp);
    for (int i = 0; i < MAX_TOKENS; i++) {
      if (r->tokens[i]) free(r->tokens[i]);
    }
    free(r);
  }
}

int csv_next_line(struct csv_reader *r) {
  if (!r || !r->fp) return -1;

  if (fgets(r->line, MAX_LINE_LEN, r->fp) == NULL) return 0;

  r->ntokens = 0;
  for (int i = 0; i < MAX_TOKENS; i++) {
    r->tokens[i] = NULL;
  }

  char *token = strtok(r->line, ",");
  while (token && r->ntokens < MAX_TOKENS) {
    r->tokens[r->ntokens++] = token;
    token = strtok(NULL, ",");
  }

  return 1;
}

char *csv_get_token(struct csv_reader *r, int index) {
  if (!r || index < 0 || index >= r->ntokens) return NULL;
  return r->tokens[index];
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s filename\n", argv[0]);
    return 1;
  }

  struct csv_reader *r = csv_open(argv[1]);
  if (!r) {
    perror("Error opening file");
    return 1;
  }

  while (csv_next_line(r)) {
    for (int i = 0; i < r->ntokens; i++) {
      printf("%s ", r->tokens[i]);
    }
    printf("\n");
  }

  csv_close(r);

  return 0;
}